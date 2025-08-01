CXX       := g++
CXXFLAGS  := -std=c++17 -O2 -Wall
INCLUDES  := -I.
BUILD_DIR := obj

# all the .cpp files
SRCS      := chatbot.cpp main.cpp TextVectorizer.cpp test-vectorizer.cpp

# all .o paths (used for the chatbot build)
OBJS      := $(SRCS:%.cpp=$(BUILD_DIR)/%.o)

# split object sets
CHATBOT_OBJS      := $(BUILD_DIR)/chatbot.o $(BUILD_DIR)/TextVectorizer.o $(BUILD_DIR)/main.o
TESTVEC_OBJS      := $(BUILD_DIR)/TextVectorizer.o $(BUILD_DIR)/test-vectorizer.o

.PHONY: all clean chatbot test-vectorizer

all: chatbot test-vectorizer

# build the chatbot binary
chatbot: $(CHATBOT_OBJS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) \
	$^ -o chatbot

# build the test-vectorizer binary
test-vectorizer: $(TESTVEC_OBJS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) \
	$^ -o test-vectorizer

# compile any .cpp → .o under obj/
$(BUILD_DIR)/%.o: %.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(BUILD_DIR)/* chatbot test-vectorizer

