#pragma once

#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace retranslate {

struct LangPair {
  std::string source;
  std::string target;

  bool operator==(const LangPair& other) const {
    return source == other.source && target == other.target;
  }
};

inline std::string to_lower_ascii(std::string_view s) {
  std::string out;
  out.reserve(s.size());
  for (unsigned char c : s) {
    if (c >= 'A' && c <= 'Z') {
      out.push_back(static_cast<char>(c - 'A' + 'a'));
    } else {
      out.push_back(static_cast<char>(c));
    }
  }
  return out;
}

inline std::string pair_key(const LangPair& pair) {
  return pair.source + "-" + pair.target;
}

// Parse "en-ru" into codes (no registry validation here).
inline bool parse_pair_token(std::string_view token, LangPair& out) {
  const std::size_t dash = token.find('-');
  if (dash == std::string_view::npos || dash == 0 || dash + 1 >= token.size()) {
    return false;
  }
  if (token.find('-', dash + 1) != std::string_view::npos) {
    return false;
  }
  out.source = to_lower_ascii(token.substr(0, dash));
  out.target = to_lower_ascii(token.substr(dash + 1));
  return !out.source.empty() && !out.target.empty() && out.source != out.target;
}

struct Entry {
  std::vector<std::string> senses;
};

struct LookupHit {
  std::string normalized_key;
  std::string lemma_key;
  std::vector<std::string> senses;
  std::string attribution;
  bool via_inflection = false;
};

struct LookupMiss {
  std::string normalized_key;
  std::string reason;
};

struct LookupResult {
  bool found = false;
  LookupHit hit{};
  LookupMiss miss{};

  static LookupResult ok(LookupHit h) {
    LookupResult r;
    r.found = true;
    r.hit = std::move(h);
    return r;
  }

  static LookupResult not_found(LookupMiss m) {
    LookupResult r;
    r.found = false;
    r.miss = std::move(m);
    return r;
  }
};

struct NormalizeResult {
  bool ok = false;
  std::string text;
  std::string error;  // empty | invalid_utf8
};

}  // namespace retranslate
