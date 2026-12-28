#include "../header_files/Document.h"
#include <sstream>
#include <algorithm>
#include <cctype>

Document::Document() : title(""), content("") {}

Document::Document(const string& title, const string& content)
    : title(title), content(content) {}

void Document::setContent(const string& content) {
    this->content = content;
}

string Document::getContent() const {
    return content;
}

void Document::setTitle(const string& title) {
    this->title = title;
}

string Document::getTitle() const {
    return title;
}

void Document::tokenize() {
    tokens.clear();
    istringstream iss(content);
    string word;
    while (iss >> word) {
        // Optional: clean punctuation
        word.erase(remove_if(word.begin(), word.end(), [](unsigned char character) {
            return std::ispunct(character) != 0;
        }), word.end());
        transform(word.begin(), word.end(), word.begin(), [](unsigned char character) {
            return static_cast<char>(std::tolower(character));
        });
        tokens.push_back(word);
    }
}

vector<string> Document::getTokens() const {
    return tokens;
}
