#include "retranslate/infra/dict_file_loader.hpp"

#include "retranslate/infra/memory_catalog.hpp"

#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <vector>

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

std::vector<std::string> split_senses(std::string_view s) {
  std::vector<std::string> out;
  std::size_t start = 0;
  while (start <= s.size()) {
    const std::size_t bar = s.find('|', start);
    const std::string part =
        trim_ascii(s.substr(start, bar == std::string_view::npos
                                       ? s.size() - start
                                       : bar - start));
    if (!part.empty()) {
      out.push_back(part);
    }
    if (bar == std::string_view::npos) {
      break;
    }
    start = bar + 1;
  }
  return out;
}

}  // namespace

DictFileLoader::DictFileLoader(std::shared_ptr<ITextNormalizer> normalizer)
    : normalizer_(std::move(normalizer)) {}

std::unique_ptr<IDictionaryCatalog> DictFileLoader::load(
    const std::string& path, const ILanguageRegistry& registry) const {
  std::ifstream in(path);
  if (!in) {
    throw std::runtime_error("cannot open dictionary pack: " + path);
  }

  auto catalog = std::make_unique<MemoryDictionaryCatalog>();
  LangPair current_pair;
  bool have_pair = false;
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

    if (trimmed.rfind("@meta", 0) == 0) {
      const std::size_t eq = trimmed.find("attribution=");
      if (eq != std::string::npos) {
        const std::string attribution = trim_ascii(trimmed.substr(eq + 12));
        if (!normalizer_->is_well_formed_utf8(attribution)) {
          throw std::runtime_error(
              "invalid UTF-8 in attribution at line " +
              std::to_string(line_no));
        }
        catalog->set_attribution(attribution);
      }
      continue;
    }

    if (trimmed.rfind("@pair", 0) == 0) {
      std::istringstream iss(trimmed);
      std::string tag;
      std::string pair_token;
      iss >> tag >> pair_token;
      auto resolved = registry.resolve_pair(pair_token);
      if (!resolved) {
        throw std::runtime_error(
            "pair not allowed by language config at line " +
            std::to_string(line_no) + ": " + pair_token);
      }
      current_pair = *resolved;
      have_pair = true;
      continue;
    }

    if (!have_pair) {
      throw std::runtime_error("entry before @pair at line " +
                               std::to_string(line_no));
    }

    std::istringstream iss(trimmed);
    std::string kind;
    iss >> kind;
    if (kind == "entry") {
      std::string key;
      iss >> key;
      std::string rest;
      std::getline(iss, rest);
      rest = trim_ascii(rest);
      if (key.empty() || rest.empty()) {
        throw std::runtime_error("invalid entry at line " +
                                 std::to_string(line_no));
      }
      const NormalizeResult norm = normalizer_->normalize(key);
      if (!norm.ok) {
        throw std::runtime_error("invalid UTF-8 in entry key at line " +
                                 std::to_string(line_no));
      }
      if (!norm.error.empty() || norm.text.empty()) {
        throw std::runtime_error("entry key not a single word at line " +
                                 std::to_string(line_no));
      }
      auto senses = split_senses(rest);
      if (senses.empty()) {
        throw std::runtime_error("empty senses at line " +
                                 std::to_string(line_no));
      }
      for (const auto& sense : senses) {
        if (!normalizer_->is_well_formed_utf8(sense)) {
          throw std::runtime_error("invalid UTF-8 in sense at line " +
                                   std::to_string(line_no));
        }
      }
      if (!catalog->try_put_entry(current_pair, norm.text,
                                  Entry{std::move(senses)})) {
        throw std::runtime_error("duplicate normalized entry key at line " +
                                 std::to_string(line_no) + ": " + norm.text);
      }
      continue;
    }

    if (kind == "alias") {
      std::string from;
      std::string to;
      iss >> from >> to;
      if (from.empty() || to.empty()) {
        throw std::runtime_error("invalid alias at line " +
                                 std::to_string(line_no));
      }
      const NormalizeResult from_n = normalizer_->normalize(from);
      const NormalizeResult to_n = normalizer_->normalize(to);
      if (!from_n.ok || !to_n.ok) {
        throw std::runtime_error("invalid UTF-8 in alias at line " +
                                 std::to_string(line_no));
      }
      if (!from_n.error.empty() || !to_n.error.empty() || from_n.text.empty() ||
          to_n.text.empty()) {
        throw std::runtime_error("alias not single-word at line " +
                                 std::to_string(line_no));
      }
      if (!catalog->try_put_alias(current_pair, from_n.text, to_n.text)) {
        throw std::runtime_error("duplicate alias form at line " +
                                 std::to_string(line_no) + ": " + from_n.text);
      }
      continue;
    }

    throw std::runtime_error("unknown directive at line " +
                             std::to_string(line_no) + ": " + kind);
  }

  if (in.bad() || (in.fail() && !in.eof())) {
    throw std::runtime_error("read error while loading dictionary pack: " +
                             path);
  }

  if (catalog->total_entry_count() == 0) {
    throw std::runtime_error("dictionary pack is empty (no entries): " + path);
  }

  catalog->validate_aliases_or_throw();
  return catalog;
}

}  // namespace retranslate
