#include "retranslate/infra/language_registry.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace retranslate {
namespace {

std::string trim_ascii(std::string_view s) {
  std::size_t b = 0;
  while (b < s.size() && (s[b] == ' ' || s[b] == '\t' || s[b] == '\r')) {
    ++b;
  }
  std::size_t e = s.size();
  while (e > b && (s[e - 1] == ' ' || s[e - 1] == '\t' || s[e - 1] == '\r')) {
    --e;
  }
  return std::string(s.substr(b, e - b));
}

bool valid_lang_code(std::string_view code) {
  if (code.empty() || code.size() > 16) {
    return false;
  }
  for (unsigned char c : code) {
    if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))) {
      return false;
    }
  }
  return true;
}

}  // namespace

FileLanguageRegistry FileLanguageRegistry::load_from_file(
    const std::string& path) {
  std::ifstream in(path);
  if (!in) {
    throw std::runtime_error("cannot open language config: " + path);
  }

  FileLanguageRegistry reg;
  std::string line;
  std::size_t line_no = 0;
  while (std::getline(in, line)) {
    ++line_no;
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    const std::string trimmed = trim_ascii(line);
    if (trimmed.empty() || trimmed[0] == '#') {
      continue;
    }

    std::istringstream iss(trimmed);
    std::string kind;
    iss >> kind;
    if (kind == "lang") {
      std::string code;
      iss >> code;
      code = to_lower_ascii(code);
      if (!valid_lang_code(code)) {
        throw std::runtime_error("invalid lang code at line " +
                                 std::to_string(line_no));
      }
      if (reg.language_set_.count(code)) {
        throw std::runtime_error("duplicate lang at line " +
                                 std::to_string(line_no) + ": " + code);
      }
      reg.language_set_.insert(code);
      reg.languages_.push_back(code);
      continue;
    }

    if (kind == "pair") {
      std::string token;
      iss >> token;
      LangPair pair;
      if (!parse_pair_token(token, pair)) {
        throw std::runtime_error("invalid pair at line " +
                                 std::to_string(line_no));
      }
      if (!reg.language_set_.count(pair.source) ||
          !reg.language_set_.count(pair.target)) {
        throw std::runtime_error(
            "pair references unknown language at line " +
            std::to_string(line_no) + ": " + token);
      }
      const std::string key = pair_key(pair);
      if (reg.pair_set_.count(key)) {
        throw std::runtime_error("duplicate pair at line " +
                                 std::to_string(line_no) + ": " + key);
      }
      reg.pair_set_.insert(key);
      reg.pairs_.push_back(std::move(pair));
      continue;
    }

    throw std::runtime_error("unknown language-config directive at line " +
                             std::to_string(line_no) + ": " + kind);
  }

  if (in.bad() || (in.fail() && !in.eof())) {
    throw std::runtime_error("read error while loading language config: " +
                             path);
  }

  if (reg.languages_.empty()) {
    throw std::runtime_error("language config has no languages: " + path);
  }
  if (reg.pairs_.empty()) {
    throw std::runtime_error("language config has no pairs: " + path);
  }
  return reg;
}

bool FileLanguageRegistry::has_language(std::string_view code) const {
  return language_set_.count(to_lower_ascii(code)) > 0;
}

bool FileLanguageRegistry::has_pair(const LangPair& pair) const {
  return pair_set_.count(pair_key(pair)) > 0;
}

std::optional<LangPair> FileLanguageRegistry::resolve_pair(
    std::string_view token) const {
  LangPair pair;
  if (!parse_pair_token(token, pair)) {
    return std::nullopt;
  }
  if (!has_pair(pair)) {
    return std::nullopt;
  }
  return pair;
}

const std::vector<std::string>& FileLanguageRegistry::languages() const {
  return languages_;
}

const std::vector<LangPair>& FileLanguageRegistry::pairs() const {
  return pairs_;
}

}  // namespace retranslate
