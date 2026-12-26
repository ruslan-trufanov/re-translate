#include "retranslate/app/dictionary_factory.hpp"

#include "retranslate/infra/basic_normalizer.hpp"
#include "retranslate/infra/dict_file_loader.hpp"
#include "retranslate/infra/language_registry.hpp"
#include "retranslate/infra/lookup_handlers.hpp"

namespace retranslate {

LookupService DictionaryFactory::from_pack_file(
    const std::string& pack_path, const std::string& languages_config_path,
    std::shared_ptr<IDictionaryPackLoader> loader,
    std::shared_ptr<ITextNormalizer> normalizer) {
  if (!normalizer) {
    normalizer = std::make_shared<BasicTextNormalizer>();
  }
  if (!loader) {
    loader = std::make_shared<DictFileLoader>(normalizer);
  }

  auto registry = std::make_shared<FileLanguageRegistry>(
      FileLanguageRegistry::load_from_file(languages_config_path));
  std::shared_ptr<IDictionaryCatalog> catalog =
      loader->load(pack_path, *registry);

  auto exact = std::make_shared<ExactLookupHandler>();
  auto alias = std::make_shared<AliasLookupHandler>();
  exact->set_next(alias);

  return LookupService(normalizer, std::move(registry), std::move(catalog),
                       exact);
}

}  // namespace retranslate
