#pragma once

#include "retranslate/domain/ports.hpp"
#include "retranslate/infra/basic_normalizer.hpp"

#include <memory>

namespace retranslate {

class DictFileLoader final : public IDictionaryPackLoader {
 public:
  explicit DictFileLoader(std::shared_ptr<ITextNormalizer> normalizer =
                              std::make_shared<BasicTextNormalizer>());

  std::unique_ptr<IDictionaryCatalog> load(
      const std::string& path, const ILanguageRegistry& registry) const override;

 private:
  std::shared_ptr<ITextNormalizer> normalizer_;
};

}  // namespace retranslate
