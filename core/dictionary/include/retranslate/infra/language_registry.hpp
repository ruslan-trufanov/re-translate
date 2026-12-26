#pragma once

#include "retranslate/domain/ports.hpp"

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace retranslate {

class FileLanguageRegistry final : public ILanguageRegistry {
 public:
  static FileLanguageRegistry load_from_file(const std::string& path);

  bool has_language(std::string_view code) const override;
  bool has_pair(const LangPair& pair) const override;
  std::optional<LangPair> resolve_pair(std::string_view token) const override;
  const std::vector<std::string>& languages() const override;
  const std::vector<LangPair>& pairs() const override;

 private:
  std::vector<std::string> languages_;
  std::vector<LangPair> pairs_;
  std::unordered_set<std::string> language_set_;
  std::unordered_set<std::string> pair_set_;
};

}  // namespace retranslate
