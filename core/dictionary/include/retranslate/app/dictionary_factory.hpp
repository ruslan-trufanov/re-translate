#pragma once

#include "retranslate/app/lookup_service.hpp"
#include "retranslate/domain/ports.hpp"

#include <memory>
#include <string>

namespace retranslate {

class DictionaryFactory {
 public:
  static LookupService from_pack_file(
      const std::string& pack_path, const std::string& languages_config_path,
      std::shared_ptr<IDictionaryPackLoader> loader = nullptr,
      std::shared_ptr<ITextNormalizer> normalizer = nullptr);
};

}  // namespace retranslate
