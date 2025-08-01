#include <iostream>
#include "chatbot.h"

int main() {
    ChatBot bot;
    std::string line;

    std::cout << "ChatBot: Hello! Type 'bye' to exit.\n";
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line) || line == "bye")
            break;

        std::cout << "ChatBot: " << bot.getResponse(line) << "\n";
    }
    std::cout << "ChatBot: Goodbye!\n";
    return 0;
}

