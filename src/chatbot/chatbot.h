#ifndef CHATBOT_H
#define CHATBOT_H

#include <string>
#include <vector>
#include <unordered_map>
#include "TextVectorizer.h"

class ChatBot {
public:
    ChatBot();
    std::string getResponse(const std::string& input);
    std::vector<std::string> allReplies;
    TextVectorizer vectorizer;
    std::vector<std::vector<double>> replyVectors;

private:
    std::unordered_map<std::string, std::vector<std::string>> responses;
    std::string toLower(const std::string &str);
};

#endif // CHATBOT_H

