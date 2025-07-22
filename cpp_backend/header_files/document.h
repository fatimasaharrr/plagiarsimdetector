#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <string>
#include <vector>



using namespace std;

class Document {
private:
    string content;
    string title;
    vector<string> tokens;

public:
    Document();
    Document(const string& title, const string& content);

    void setContent(const string& content);
    string getContent() const;

    void setTitle(const string& title);
    string getTitle() const;

    void tokenize();  // Tokenizes the content into words
    vector<string> getTokens() const;


   
 

};

#endif // DOCUMENT_H
