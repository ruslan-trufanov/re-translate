#pragma once

#include "retranslate/domain/ports.hpp"

namespace retranslate {

class BasicTextNormalizer final : public ITextNormalizer {
 public:
  NormalizeResult normalize(std::string_view raw) const override;
  bool is_well_formed_utf8(std::string_view text) const override;
};

}  // namespace retranslate
