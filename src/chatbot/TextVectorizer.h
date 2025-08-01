#ifndef TEXTVECTORIZER_H
#define TEXTVECTORIZER_H

#include <string>
#include <vector>
#include <unordered_map>

class TextVectorizer {
public:
    // Fit on a corpus of documents (responses)
    void fit(const std::vector<std::string>& docs);

    // Transform a single document into TFIDF vector
    std::vector<double> transform(const std::string& doc) const;

    // Cosine similarity between two vectors
    static double cosineSimilarity(const std::vector<double>& a,
                                   const std::vector<double>& b);

    // Returns the number of unique terms in the fitted vocabulary
    size_t getVocabularySize() const {
        return vocabIndex.size();
    }

private:
    std::unordered_map<std::string, int> vocabIndex; // term → index
    std::vector<double> idf;                         // inverse doc freq

    // Tokenize by whitespace (you can extend with punctuation stripping)
    static std::vector<std::string> tokenize(const std::string& text);
};

#endif // TEXTVECTORIZER_H

