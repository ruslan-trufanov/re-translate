#pragma once

#include "retranslate/domain/ports.hpp"

#include <string>
#include <unordered_map>

namespace retranslate {

class MemoryDictionaryCatalog final : public IDictionaryCatalog {
 public:
  using EntryMap = std::unordered_map<std::string, Entry>;
  using AliasMap = std::unordered_map<std::string, std::string>;

  void set_attribution(std::string attribution);
  // Returns false if a normalized key already exists for the pair.
  bool try_put_entry(const LangPair& pair, std::string normalized_key, Entry entry);
  bool try_put_alias(const LangPair& pair, std::string normalized_form,
                     std::string normalized_lemma);
  void validate_aliases_or_throw() const;

  const std::string& attribution() const override;
  bool has_pair(const LangPair& pair) const override;
  std::optional<Entry> find_entry(const LangPair& pair,
                                  std::string_view normalized_key) const override;
  std::optional<std::string> find_alias_lemma(
      const LangPair& pair, std::string_view normalized_form) const override;
  std::size_t entry_count(const LangPair& pair) const override;
  std::size_t alias_count(const LangPair& pair) const override;
  std::size_t total_entry_count() const;

 private:
  std::string attribution_ = "unspecified";
  std::unordered_map<std::string, EntryMap> entries_by_pair_;
  std::unordered_map<std::string, AliasMap> aliases_by_pair_;
};

}  // namespace retranslate
