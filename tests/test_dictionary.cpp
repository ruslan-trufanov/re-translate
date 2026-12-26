#include "retranslate/app/dictionary_factory.hpp"
#include "retranslate/infra/basic_normalizer.hpp"

#include <iostream>
#include <string>

namespace {

int failures = 0;

void expect(bool cond, const std::string& msg) {
  if (!cond) {
    std::cerr << "FAIL: " << msg << "\n";
    ++failures;
  } else {
    std::cout << "ok: " << msg << "\n";
  }
}

bool load_throws(const std::string& pack, const std::string& langs,
                 const std::string& needle) {
  try {
    retranslate::DictionaryFactory::from_pack_file(pack, langs);
    std::cerr << "FAIL: expected throw for " << pack << "\n";
    ++failures;
    return false;
  } catch (const std::exception& ex) {
    const std::string msg = ex.what();
    const bool ok = msg.find(needle) != std::string::npos;
    expect(ok, std::string("load error contains '") + needle + "': " + msg);
    return ok;
  }
}

}  // namespace

int main(int argc, char** argv) {
  const char* pack =
      argc > 1 ? argv[1] : "fixtures/synthetic_en_ru.dict";
  const char* langs = argc > 2 ? argv[2] : "config/languages.conf";

  try {
    const auto service =
        retranslate::DictionaryFactory::from_pack_file(pack, langs);
    const auto& catalog = service.catalog();
    const auto& registry = service.registry();

    expect(registry.has_language("en") && registry.has_language("ru"),
           "registry languages");
    expect(registry.has_pair({"en", "ru"}) && registry.has_pair({"ru", "en"}),
           "registry pairs");
    expect(catalog.attribution() == "synthetic-fixtures-v1", "attribution");

    // Exact + all polysemous senses preserved
    {
      const auto result = service.lookup("en-ru", "hello");
      expect(result.found, "exact hello");
      if (result.found) {
        expect(result.hit.senses.size() == 3, "hello keeps 3 senses");
        if (result.hit.senses.size() >= 3) {
          expect(result.hit.senses[0] == "привет" &&
                     result.hit.senses[1] == "здравствуйте" &&
                     result.hit.senses[2] == "алло",
                 "hello sense order preserved");
        }
        expect(!result.hit.via_inflection, "hello not inflection");
      }
    }

    // Edge Unicode whitespace + punctuation
    {
      const std::string raw = std::string("\xC2\xA0") + "\"Hello,\"" +
                              std::string("\xE2\x80\xAF");  // NBSP + NNBSP
      const auto result = service.lookup("en-ru", raw);
      expect(result.found, "unicode edge spaces stripped");
      if (result.found) {
        expect(result.hit.normalized_key == "hello", "normalized hello");
      }
    }

    // Internal Unicode whitespace → multi_word
    {
      const std::string raw =
          std::string("hello") + "\xC2\xA0" + "world";  // NBSP inside
      const auto result = service.lookup("en-ru", raw);
      expect(!result.found, "internal NBSP is multi_word");
      if (!result.found) {
        expect(result.miss.reason == "multi_word", "reason multi_word");
      }
    }

    // U+0085 NEXT LINE — edge strip + internal multi_word
    {
      const std::string edge = std::string("\xC2\x85") + "hello";
      const auto edge_hit = service.lookup("en-ru", edge);
      expect(edge_hit.found && edge_hit.hit.normalized_key == "hello",
             "U+0085 edge stripped");

      const std::string mid =
          std::string("hello") + "\xC2\x85" + "world";
      const auto mid_miss = service.lookup("en-ru", mid);
      expect(!mid_miss.found && mid_miss.miss.reason == "multi_word",
             "U+0085 internal is multi_word");
    }

    // Corrupted UTF-8
    {
      const std::string raw = "hel\xFF\xFElo";
      const auto result = service.lookup("en-ru", raw);
      expect(!result.found, "corrupt utf8 miss");
      if (!result.found) {
        expect(result.miss.reason == "invalid_utf8", "reason invalid_utf8");
      }
    }

    // UTF-8 encoded surrogate code point U+D800 (ed a0 80) must be rejected
    {
      retranslate::BasicTextNormalizer n;
      const std::string surrogate = "\xED\xA0\x80";
      const auto bad = n.normalize(surrogate);
      expect(!bad.ok && bad.error == "invalid_utf8",
             "normalize rejects UTF-8 surrogate U+D800");
      const auto lookup = service.lookup("en-ru", surrogate);
      expect(!lookup.found && lookup.miss.reason == "invalid_utf8",
             "lookup rejects UTF-8 surrogate");
    }

    // Inflection alias
    {
      const auto result = service.lookup("en-ru", "running");
      expect(result.found && result.hit.via_inflection &&
                 result.hit.lemma_key == "run",
             "running→run");
    }

    // Exact wins over conflicting alias
    {
      const auto result = service.lookup("en-ru", "bank");
      expect(result.found, "bank found");
      if (result.found) {
        expect(!result.hit.via_inflection, "exact beats conflicting alias");
        expect(result.hit.senses.size() == 2, "bank both senses");
        if (result.hit.senses.size() >= 2) {
          expect(result.hit.senses[0] == "банк" &&
                     result.hit.senses[1] == "берег",
                 "bank senses not from alias target");
        }
      }
    }

    // RU ё + unknown pair + wrong direction + missing word
    {
      const auto yolka = service.lookup("ru-en", "Ёлка!");
      expect(yolka.found && yolka.hit.normalized_key == "ёлка", "ёлка");

      const auto bad_pair = service.lookup("en-uk", "hello");
      expect(!bad_pair.found && bad_pair.miss.reason == "unknown_pair",
             "unknown pair");

      const auto wrong = service.lookup("en-ru", "привет");
      expect(!wrong.found, "wrong direction");

      const auto missing = service.lookup("en-ru", "xyzzy");
      expect(!missing.found && missing.miss.reason == "not_found", "not_found");
    }

    // Normalizer unit checks
    {
      retranslate::BasicTextNormalizer n;
      const auto ok = n.normalize("КНИГА...");
      expect(ok.ok && ok.text == "книга", "normalize cyrillic");
      const auto bad = n.normalize(std::string("\x80", 1) + "abc");
      expect(!bad.ok && bad.error == "invalid_utf8", "normalize rejects utf8");
    }

    // Pack load failures
    load_throws("fixtures/bad/empty.dict", langs, "empty");
    load_throws("fixtures/bad/duplicate_entry.dict", langs, "duplicate");
    load_throws("fixtures/bad/broken_alias.dict", langs, "missing lemma");
    load_throws("fixtures/bad/cyclic_alias.dict", langs, "cyclic");
    load_throws("fixtures/bad/missing_no_such.dict", langs, "cannot open");
    load_throws("fixtures/bad/bad_sense_utf8.dict", langs, "invalid UTF-8 in sense");
    load_throws("fixtures/bad/bad_attribution_utf8.dict", langs,
                "invalid UTF-8 in attribution");

    // Unreadable / empty language config
    load_throws(pack, "config/no-such-languages.conf", "cannot open language");

  } catch (const std::exception& ex) {
    std::cerr << "FAIL: exception: " << ex.what() << "\n";
    return 1;
  }

  if (failures) {
    std::cerr << failures << " failure(s)\n";
    return 1;
  }
  std::cout << "All tests passed.\n";
  return 0;
}
