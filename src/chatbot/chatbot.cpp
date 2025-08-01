#include "chatbot.h"
#include <algorithm>
#include <random>
#include <ctime>

ChatBot::ChatBot() {
    // seed random
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // collect all canned replies
    allReplies = {
        "Hi there!", "Hello!", "Hey!",
        "How can I assist you?", "What do you need help with?",
        "Goodbye!", "See you later!", "Farewell!"
    };

    // fit vectorizer on the reply corpus
    vectorizer.fit(allReplies);

    // precompute reply vectors
    for (auto &r : allReplies) {
        replyVectors.push_back(vectorizer.transform(r));
    }
}

std::string ChatBot::toLower(const std::string &str) {
    std::string lower = str;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return lower;
}

std::string ChatBot::getResponse(const std::string &input) {
    // vectorize the user input
    auto inputVec = vectorizer.transform(input);

    // find best match by cosine similarity
    double bestScore = 0.0;
    int bestIdx = 0;
    for (size_t i = 0; i < replyVectors.size(); ++i) {
        double score = TextVectorizer::cosineSimilarity(inputVec, replyVectors[i]);
        if (score > bestScore) {
            bestScore = score;
            bestIdx = i;
        }
    }
    return allReplies[bestIdx];
}

