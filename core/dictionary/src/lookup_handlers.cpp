#include "retranslate/infra/lookup_handlers.hpp"

#include <unordered_set>

namespace retranslate {

void LookupHandlerBase::set_next(std::shared_ptr<ILookupHandler> next) {
  next_ = std::move(next);
}

LookupResult LookupHandlerBase::handle(const LangPair& pair,
                                       std::string_view normalized_key,
                                       const IDictionaryCatalog& catalog) const {
  LookupResult result = try_handle(pair, normalized_key, catalog);
  if (result.found) {
    return result;
  }
  if (next_) {
    return next_->handle(pair, normalized_key, catalog);
  }
  return LookupResult::not_found(
      LookupMiss{std::string(normalized_key), "not_found"});
}

LookupResult ExactLookupHandler::try_handle(
    const LangPair& pair, std::string_view normalized_key,
    const IDictionaryCatalog& catalog) const {
  const auto entry = catalog.find_entry(pair, normalized_key);
  if (!entry) {
    return LookupResult::not_found(
        LookupMiss{std::string(normalized_key), "exact_miss"});
  }
  LookupHit hit;
  hit.normalized_key = std::string(normalized_key);
  hit.lemma_key = std::string(normalized_key);
  hit.senses = entry->senses;
  hit.attribution = catalog.attribution();
  hit.via_inflection = false;
  return LookupResult::ok(std::move(hit));
}

LookupResult AliasLookupHandler::try_handle(
    const LangPair& pair, std::string_view normalized_key,
    const IDictionaryCatalog& catalog) const {
  // Follow alias chain to a lemma entry; refuse cycles (defense in depth —
  // loader should already reject them).
  std::unordered_set<std::string> seen;
  std::string current(normalized_key);
  bool used_alias = false;

  for (;;) {
    if (!seen.insert(current).second) {
      return LookupResult::not_found(
          LookupMiss{std::string(normalized_key), "cyclic_alias"});
    }
    const auto entry = catalog.find_entry(pair, current);
    if (entry) {
      if (!used_alias) {
        // Exact handler should have caught this; treat as miss for this node.
        return LookupResult::not_found(
            LookupMiss{std::string(normalized_key), "alias_miss"});
      }
      LookupHit hit;
      hit.normalized_key = std::string(normalized_key);
      hit.lemma_key = current;
      hit.senses = entry->senses;
      hit.attribution = catalog.attribution();
      hit.via_inflection = true;
      return LookupResult::ok(std::move(hit));
    }
    const auto next = catalog.find_alias_lemma(pair, current);
    if (!next) {
      return LookupResult::not_found(LookupMiss{
          std::string(normalized_key),
          used_alias ? "broken_alias" : "alias_miss"});
    }
    used_alias = true;
    current = *next;
  }
}

}  // namespace retranslate
