#pragma once

#include "retranslate/domain/ports.hpp"
#include "retranslate/domain/types.hpp"

#include <memory>
#include <string_view>

namespace retranslate {

class LookupService {
 public:
  LookupService(std::shared_ptr<ITextNormalizer> normalizer,
                std::shared_ptr<ILanguageRegistry> registry,
                std::shared_ptr<IDictionaryCatalog> catalog,
                std::shared_ptr<ILookupHandler> chain);

  LookupResult lookup(const LangPair& pair, std::string_view raw_text) const;
  LookupResult lookup(std::string_view pair_token,
                      std::string_view raw_text) const;

  const IDictionaryCatalog& catalog() const { return *catalog_; }
  const ITextNormalizer& normalizer() const { return *normalizer_; }
  const ILanguageRegistry& registry() const { return *registry_; }

 private:
  std::shared_ptr<ITextNormalizer> normalizer_;
  std::shared_ptr<ILanguageRegistry> registry_;
  std::shared_ptr<IDictionaryCatalog> catalog_;
  std::shared_ptr<ILookupHandler> chain_;
};

}  // namespace retranslate
