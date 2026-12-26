#pragma once

#include "retranslate/domain/ports.hpp"

#include <memory>

namespace retranslate {

class LookupHandlerBase : public ILookupHandler {
 public:
  void set_next(std::shared_ptr<ILookupHandler> next) override;
  LookupResult handle(const LangPair& pair, std::string_view normalized_key,
                      const IDictionaryCatalog& catalog) const override;

 protected:
  virtual LookupResult try_handle(const LangPair& pair,
                                  std::string_view normalized_key,
                                  const IDictionaryCatalog& catalog) const = 0;

 private:
  std::shared_ptr<ILookupHandler> next_;
};

class ExactLookupHandler final : public LookupHandlerBase {
 protected:
  LookupResult try_handle(const LangPair& pair, std::string_view normalized_key,
                          const IDictionaryCatalog& catalog) const override;
};

class AliasLookupHandler final : public LookupHandlerBase {
 protected:
  LookupResult try_handle(const LangPair& pair, std::string_view normalized_key,
                          const IDictionaryCatalog& catalog) const override;
};

}  // namespace retranslate
