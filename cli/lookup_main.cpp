#include "retranslate/app/dictionary_factory.hpp"
#include "retranslate/domain/types.hpp"

#include <iostream>
#include <string>

namespace {

void usage(const char* argv0) {
  std::cerr
      << "Usage:\n"
      << "  " << argv0
      << " <pack.dict> <languages.conf> <pair> <word...>\n"
      << "\n"
      << "Offline single-word lookup. Pair must exist in languages.conf.\n";
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 5) {
    usage(argv[0]);
    return 2;
  }

  std::string word = argv[4];
  for (int i = 5; i < argc; ++i) {
    word.push_back(' ');
    word += argv[i];
  }

  try {
    const auto service =
        retranslate::DictionaryFactory::from_pack_file(argv[1], argv[2]);
    const auto result = service.lookup(argv[3], word);
    if (!result.found) {
      std::cout << "NOT_FOUND\n";
      std::cout << "normalized=" << result.miss.normalized_key << "\n";
      std::cout << "reason=" << result.miss.reason << "\n";
      return 1;
    }

    const auto& hit = result.hit;
    std::cout << "FOUND\n";
    std::cout << "pair=" << argv[3] << "\n";
    std::cout << "normalized=" << hit.normalized_key << "\n";
    std::cout << "lemma=" << hit.lemma_key << "\n";
    std::cout << "via_inflection=" << (hit.via_inflection ? "true" : "false")
              << "\n";
    std::cout << "attribution=" << hit.attribution << "\n";
    std::cout << "senses=";
    for (std::size_t i = 0; i < hit.senses.size(); ++i) {
      if (i) {
        std::cout << " | ";
      }
      std::cout << hit.senses[i];
    }
    std::cout << "\n";
    return 0;
  } catch (const std::exception& ex) {
    std::cerr << "error: " << ex.what() << "\n";
    return 2;
  }
}
