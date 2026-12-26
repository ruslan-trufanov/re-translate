#include "retranslate/infra/basic_normalizer.hpp"

#include <vector>

namespace retranslate {
namespace {

bool utf8_next(std::string_view s, std::size_t& i, char32_t& cp) {
  if (i >= s.size()) {
    return false;
  }
  const auto b0 = static_cast<unsigned char>(s[i]);
  if (b0 < 0x80) {
    cp = b0;
    ++i;
    return true;
  }
  if ((b0 & 0xE0) == 0xC0 && i + 1 < s.size()) {
    const auto b1 = static_cast<unsigned char>(s[i + 1]);
    if ((b1 & 0xC0) != 0x80) {
      return false;
    }
    cp = (static_cast<char32_t>(b0 & 0x1F) << 6) | (b1 & 0x3F);
    if (cp < 0x80) {
      return false;  // overlong
    }
    i += 2;
    return true;
  }
  if ((b0 & 0xF0) == 0xE0 && i + 2 < s.size()) {
    const auto b1 = static_cast<unsigned char>(s[i + 1]);
    const auto b2 = static_cast<unsigned char>(s[i + 2]);
    if ((b1 & 0xC0) != 0x80 || (b2 & 0xC0) != 0x80) {
      return false;
    }
    cp = (static_cast<char32_t>(b0 & 0x0F) << 12) |
         (static_cast<char32_t>(b1 & 0x3F) << 6) | (b2 & 0x3F);
    if (cp < 0x800) {
      return false;  // overlong
    }
    if (cp >= 0xD800 && cp <= 0xDFFF) {
      return false;  // UTF-16 surrogates are invalid in UTF-8
    }
    i += 3;
    return true;
  }
  if ((b0 & 0xF8) == 0xF0 && i + 3 < s.size()) {
    const auto b1 = static_cast<unsigned char>(s[i + 1]);
    const auto b2 = static_cast<unsigned char>(s[i + 2]);
    const auto b3 = static_cast<unsigned char>(s[i + 3]);
    if ((b1 & 0xC0) != 0x80 || (b2 & 0xC0) != 0x80 || (b3 & 0xC0) != 0x80) {
      return false;
    }
    cp = (static_cast<char32_t>(b0 & 0x07) << 18) |
         (static_cast<char32_t>(b1 & 0x3F) << 12) |
         (static_cast<char32_t>(b2 & 0x3F) << 6) | (b3 & 0x3F);
    if (cp < 0x10000 || cp > 0x10FFFF) {
      return false;
    }
    i += 4;
    return true;
  }
  return false;
}

void utf8_append(std::string& out, char32_t cp) {
  if (cp < 0x80) {
    out.push_back(static_cast<char>(cp));
  } else if (cp < 0x800) {
    out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
    out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
  } else if (cp < 0x10000) {
    out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
    out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
    out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
  } else {
    out.push_back(static_cast<char>(0xF0 | (cp >> 18)));
    out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
    out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
    out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
  }
}

bool is_unicode_whitespace(char32_t cp) {
  if (cp == ' ' || cp == '\t' || cp == '\n' || cp == '\r' || cp == '\f' ||
      cp == '\v') {
    return true;
  }
  switch (cp) {
    case 0x0085:  // NEXT LINE (NEL)
    case 0x00A0:  // NBSP
    case 0x1680:
    case 0x2000:
    case 0x2001:
    case 0x2002:
    case 0x2003:
    case 0x2004:
    case 0x2005:
    case 0x2006:
    case 0x2007:
    case 0x2008:
    case 0x2009:
    case 0x200A:
    case 0x2028:
    case 0x2029:
    case 0x202F:
    case 0x205F:
    case 0x3000:
    case 0xFEFF:
      return true;
    default:
      return false;
  }
}

bool is_edge_punct(char32_t cp) {
  switch (cp) {
    case '.':
    case ',':
    case '!':
    case '?':
    case ';':
    case ':':
    case '"':
    case '\'':
    case '`':
    case '(':
    case ')':
    case '[':
    case ']':
    case '{':
    case '}':
    case '<':
    case '>':
    case '/':
    case '\\':
    case '|':
    case '*':
    case '&':
    case '#':
    case '%':
    case '@':
    case '~':
    case '^':
    case 0x00AB:
    case 0x00BB:
    case 0x2018:
    case 0x2019:
    case 0x201C:
    case 0x201D:
    case 0x201E:
    case 0x2026:
    case 0x2013:
    case 0x2014:
      return true;
    default:
      return false;
  }
}

char32_t case_fold(char32_t cp) {
  if (cp >= 'A' && cp <= 'Z') {
    return cp - 'A' + 'a';
  }
  if (cp >= 0x0410 && cp <= 0x042F) {
    return cp + 0x20;
  }
  if (cp == 0x0401) {
    return 0x0451;
  }
  if (cp >= 0x00C0 && cp <= 0x00D6) {
    return cp + 0x20;
  }
  if (cp >= 0x00D8 && cp <= 0x00DE) {
    return cp + 0x20;
  }
  return cp;
}

}  // namespace

NormalizeResult BasicTextNormalizer::normalize(std::string_view raw) const {
  std::vector<char32_t> cps;
  cps.reserve(raw.size());
  std::size_t i = 0;
  while (i < raw.size()) {
    char32_t cp = 0;
    const std::size_t before = i;
    if (!utf8_next(raw, i, cp)) {
      return NormalizeResult{false, "", "invalid_utf8"};
    }
    if (i == before) {
      return NormalizeResult{false, "", "invalid_utf8"};
    }
    cps.push_back(case_fold(cp));
  }

  std::size_t begin = 0;
  while (begin < cps.size() &&
         (is_unicode_whitespace(cps[begin]) || is_edge_punct(cps[begin]))) {
    ++begin;
  }
  std::size_t end = cps.size();
  while (end > begin && (is_unicode_whitespace(cps[end - 1]) ||
                         is_edge_punct(cps[end - 1]))) {
    --end;
  }

  // Internal Unicode whitespace ⇒ multi-word / invalid single-word key.
  for (std::size_t n = begin; n < end; ++n) {
    if (is_unicode_whitespace(cps[n])) {
      std::string marked;
      for (std::size_t k = begin; k < end; ++k) {
        if (is_unicode_whitespace(cps[k])) {
          marked.push_back(' ');
        } else {
          utf8_append(marked, cps[k]);
        }
      }
      return NormalizeResult{true, marked, "has_internal_whitespace"};
    }
  }

  std::string out;
  out.reserve(end - begin);
  for (std::size_t n = begin; n < end; ++n) {
    utf8_append(out, cps[n]);
  }
  return NormalizeResult{true, out, ""};
}

bool BasicTextNormalizer::is_well_formed_utf8(std::string_view text) const {
  std::size_t i = 0;
  while (i < text.size()) {
    char32_t cp = 0;
    const std::size_t before = i;
    if (!utf8_next(text, i, cp) || i == before) {
      return false;
    }
  }
  return true;
}

}  // namespace retranslate
