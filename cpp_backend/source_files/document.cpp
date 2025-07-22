#include "../header_files/Document.h"
#include <sstream>
#include <algorithm>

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
        word.erase(remove_if(word.begin(), word.end(), ::ispunct), word.end());
        transform(word.begin(), word.end(), word.begin(), ::tolower);
        tokens.push_back(word);
    }
}

vector<string> Document::getTokens() const {
    return tokens;
}
