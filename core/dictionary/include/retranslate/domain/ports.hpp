#pragma once

#include "retranslate/domain/types.hpp"

#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace retranslate {

class ITextNormalizer {
 public:
  virtual ~ITextNormalizer() = default;
  virtual NormalizeResult normalize(std::string_view raw) const = 0;
  // Well-formed UTF-8 only (rejects surrogates/overlong). Does not alter text.
  virtual bool is_well_formed_utf8(std::string_view text) const = 0;
};

// Extensible language/pair registry (config-driven).
class ILanguageRegistry {
 public:
  virtual ~ILanguageRegistry() = default;
  virtual bool has_language(std::string_view code) const = 0;
  virtual bool has_pair(const LangPair& pair) const = 0;
  virtual std::optional<LangPair> resolve_pair(std::string_view token) const = 0;
  virtual const std::vector<std::string>& languages() const = 0;
  virtual const std::vector<LangPair>& pairs() const = 0;
};

class IDictionaryCatalog {
 public:
  virtual ~IDictionaryCatalog() = default;
  virtual const std::string& attribution() const = 0;
  virtual bool has_pair(const LangPair& pair) const = 0;
  virtual std::optional<Entry> find_entry(
      const LangPair& pair, std::string_view normalized_key) const = 0;
  virtual std::optional<std::string> find_alias_lemma(
      const LangPair& pair, std::string_view normalized_form) const = 0;
  virtual std::size_t entry_count(const LangPair& pair) const = 0;
  virtual std::size_t alias_count(const LangPair& pair) const = 0;
};

class IDictionaryPackLoader {
 public:
  virtual ~IDictionaryPackLoader() = default;
  virtual std::unique_ptr<IDictionaryCatalog> load(
      const std::string& path, const ILanguageRegistry& registry) const = 0;
};

class ILookupHandler {
 public:
  virtual ~ILookupHandler() = default;
  virtual void set_next(std::shared_ptr<ILookupHandler> next) = 0;
  virtual LookupResult handle(const LangPair& pair,
                              std::string_view normalized_key,
                              const IDictionaryCatalog& catalog) const = 0;
};

}  // namespace retranslate
