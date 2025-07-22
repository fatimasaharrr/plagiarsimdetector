#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include "Document.h"

using namespace std;

class Student {
private:
    string name;
    string studentID;
    Document submission;

public:
    Student();
    Student(const string& name, const string& studentID, const Document& submission);

    void setName(const string& name);
    string getName() const;

    void setStudentID(const string& id);
    string getStudentID() const;

    void setSubmission(const Document& doc);
    Document getSubmission() const;
};

#endif // STUDENT_H
