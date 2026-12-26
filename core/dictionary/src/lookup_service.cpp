#include "retranslate/app/lookup_service.hpp"

namespace retranslate {

LookupService::LookupService(std::shared_ptr<ITextNormalizer> normalizer,
                             std::shared_ptr<ILanguageRegistry> registry,
                             std::shared_ptr<IDictionaryCatalog> catalog,
                             std::shared_ptr<ILookupHandler> chain)
    : normalizer_(std::move(normalizer)),
      registry_(std::move(registry)),
      catalog_(std::move(catalog)),
      chain_(std::move(chain)) {}

LookupResult LookupService::lookup(const LangPair& pair,
                                   std::string_view raw_text) const {
  if (!registry_->has_pair(pair)) {
    return LookupResult::not_found(LookupMiss{"", "unknown_pair"});
  }

  const NormalizeResult norm = normalizer_->normalize(raw_text);
  if (!norm.ok) {
    return LookupResult::not_found(LookupMiss{"", norm.error});
  }
  if (norm.text.empty()) {
    return LookupResult::not_found(LookupMiss{"", "empty"});
  }
  if (norm.error == "has_internal_whitespace") {
    return LookupResult::not_found(
        LookupMiss{norm.text, "multi_word"});
  }
  return chain_->handle(pair, norm.text, *catalog_);
}

LookupResult LookupService::lookup(std::string_view pair_token,
                                   std::string_view raw_text) const {
  const auto pair = registry_->resolve_pair(pair_token);
  if (!pair) {
    return LookupResult::not_found(LookupMiss{"", "unknown_pair"});
  }
  return lookup(*pair, raw_text);
}

}  // namespace retranslate
