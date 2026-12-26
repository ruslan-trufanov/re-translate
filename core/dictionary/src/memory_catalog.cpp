#include "retranslate/infra/memory_catalog.hpp"

#include <stdexcept>
#include <unordered_set>

namespace retranslate {

void MemoryDictionaryCatalog::set_attribution(std::string attribution) {
  attribution_ = std::move(attribution);
}

bool MemoryDictionaryCatalog::try_put_entry(const LangPair& pair,
                                            std::string normalized_key,
                                            Entry entry) {
  EntryMap& map = entries_by_pair_[pair_key(pair)];
  if (map.find(normalized_key) != map.end()) {
    return false;
  }
  map.emplace(std::move(normalized_key), std::move(entry));
  return true;
}

bool MemoryDictionaryCatalog::try_put_alias(const LangPair& pair,
                                            std::string normalized_form,
                                            std::string normalized_lemma) {
  AliasMap& map = aliases_by_pair_[pair_key(pair)];
  if (map.find(normalized_form) != map.end()) {
    return false;
  }
  map.emplace(std::move(normalized_form), std::move(normalized_lemma));
  return true;
}

void MemoryDictionaryCatalog::validate_aliases_or_throw() const {
  for (const auto& [pk, aliases] : aliases_by_pair_) {
    const auto entries_it = entries_by_pair_.find(pk);
    const EntryMap empty;
    const EntryMap& entries =
        entries_it == entries_by_pair_.end() ? empty : entries_it->second;

    for (const auto& [form, lemma] : aliases) {
      // Exact entry wins at lookup time; alias that shadows an entry is ignored
      // but allowed. Still require lemma to resolve to an entry without cycles.
      std::unordered_set<std::string> seen;
      std::string current = lemma;
      for (;;) {
        if (!seen.insert(current).second) {
          throw std::runtime_error("cyclic alias in pair " + pk + " from " +
                                   form + " via " + current);
        }
        if (entries.find(current) != entries.end()) {
          break;  // resolved to lemma entry
        }
        const auto next = aliases.find(current);
        if (next == aliases.end()) {
          throw std::runtime_error("alias to missing lemma in pair " + pk +
                                   ": " + form + " -> " + lemma);
        }
        current = next->second;
      }
    }
  }
}

const std::string& MemoryDictionaryCatalog::attribution() const {
  return attribution_;
}

bool MemoryDictionaryCatalog::has_pair(const LangPair& pair) const {
  return entries_by_pair_.find(pair_key(pair)) != entries_by_pair_.end() ||
         aliases_by_pair_.find(pair_key(pair)) != aliases_by_pair_.end();
}

std::optional<Entry> MemoryDictionaryCatalog::find_entry(
    const LangPair& pair, std::string_view normalized_key) const {
  const auto pit = entries_by_pair_.find(pair_key(pair));
  if (pit == entries_by_pair_.end()) {
    return std::nullopt;
  }
  const auto eit = pit->second.find(std::string(normalized_key));
  if (eit == pit->second.end()) {
    return std::nullopt;
  }
  return eit->second;
}

std::optional<std::string> MemoryDictionaryCatalog::find_alias_lemma(
    const LangPair& pair, std::string_view normalized_form) const {
  const auto pit = aliases_by_pair_.find(pair_key(pair));
  if (pit == aliases_by_pair_.end()) {
    return std::nullopt;
  }
  const auto ait = pit->second.find(std::string(normalized_form));
  if (ait == pit->second.end()) {
    return std::nullopt;
  }
  return ait->second;
}

std::size_t MemoryDictionaryCatalog::entry_count(const LangPair& pair) const {
  const auto it = entries_by_pair_.find(pair_key(pair));
  return it == entries_by_pair_.end() ? 0 : it->second.size();
}

std::size_t MemoryDictionaryCatalog::alias_count(const LangPair& pair) const {
  const auto it = aliases_by_pair_.find(pair_key(pair));
  return it == aliases_by_pair_.end() ? 0 : it->second.size();
}

std::size_t MemoryDictionaryCatalog::total_entry_count() const {
  std::size_t n = 0;
  for (const auto& [_, map] : entries_by_pair_) {
    n += map.size();
  }
  return n;
}

}  // namespace retranslate
