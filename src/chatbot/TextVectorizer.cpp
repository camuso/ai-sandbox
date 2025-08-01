#include "TextVectorizer.h"
#include <sstream>
#include <cmath>

void TextVectorizer::fit(const std::vector<std::string>& docs) {
    int N = docs.size();
    std::unordered_map<std::string,int> docFreq;

    // 1) Build vocabulary & document frequencies
    for (const auto& doc : docs) {
        auto tokens = tokenize(doc);
        std::unordered_map<std::string,bool> seen;
        for (auto& t : tokens) {
            if (!vocabIndex.count(t)) {
                int idx = vocabIndex.size();
                vocabIndex[t] = idx;
            }
            if (!seen[t]) {
                docFreq[t]++;
                seen[t] = true;
            }
        }
    }

    // 2) Compute IDF vector
    idf.assign(vocabIndex.size(), 0.0);
    for (auto& [term, idx] : vocabIndex) {
        double df = docFreq[term];
        idf[idx] = log((N + 1) / (df + 1)) + 1.0;  // smoothing
    }
}

std::vector<double> TextVectorizer::transform(const std::string& doc) const {
    std::vector<double> tfidf(vocabIndex.size(), 0.0);
    auto tokens = tokenize(doc);
    // Term frequencies
    std::unordered_map<int,int> count;
    for (auto& t : tokens) {
        auto it = vocabIndex.find(t);
        if (it != vocabIndex.end()) {
            count[it->second]++;
        }
    }
    // Build TFIDF vector
    for (auto& [idx, freq] : count) {
        double tf = 1 + log(freq);  // logscaled TF
        tfidf[idx] = tf * idf[idx];
    }
    return tfidf;
}

double TextVectorizer::cosineSimilarity(const std::vector<double>& a,
                                        const std::vector<double>& b) {
    double dot = 0.0, na = 0.0, nb = 0.0;
    for (size_t i = 0; i < a.size(); ++i) {
        dot += a[i] * b[i];
        na  += a[i] * a[i];
        nb  += b[i] * b[i];
    }
    if (na == 0.0 || nb == 0.0) return 0.0;
    return dot / (sqrt(na) * sqrt(nb));
}

std::vector<std::string> TextVectorizer::tokenize(const std::string& text) {
    std::vector<std::string> tokens;
    std::istringstream iss(text);
    std::string word;
    while (iss >> word) {
        // lowercase
        for (auto& c : word) c = static_cast<char>(std::tolower(c));
        tokens.push_back(word);
    }
    return tokens;
}

