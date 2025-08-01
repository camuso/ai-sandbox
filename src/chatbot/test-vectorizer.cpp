#include "TextVectorizer.h"
#include <iostream>

int main() {
    // Sample corpus
    std::vector<std::string> corpus = {
        "deep learning is fun",
        "hello world example",
        "test driving vectorizer"
    };

    TextVectorizer tv;
    tv.fit(corpus);

    // Print vocabulary
    // Use the public accessor
    std::cout << "Vocabulary size: "
              << tv.getVocabularySize()
              << std::endl;

    // Transform each corpus doc
    for (size_t i = 0; i < corpus.size(); ++i) {
        auto vec = tv.transform(corpus[i]);
        std::cout << "Doc[" << i << "]:";
        for (double x : vec) std::cout << " " << x;
        std::cout << "\n";
    }

    // Test input
    std::string query = "hello deep example";
    auto qvec = tv.transform(query);
    std::cout << "\nQuery: \"" << query << "\"\nVector:";
    for (double x : qvec) std::cout << " " << x;
    std::cout << "\n\nSimilarities:\n";
    for (size_t i = 0; i < corpus.size(); ++i) {
        double sim = TextVectorizer::cosineSimilarity(qvec,
                                                      tv.transform(corpus[i]));
        std::cout << "  vs \"" << corpus[i] << "\": " << sim << "\n";
    }

    return 0;
}

