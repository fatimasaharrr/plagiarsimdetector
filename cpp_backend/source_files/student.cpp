#include "../header_files/Student.h"

Student::Student() : name(""), studentID(""), submission(Document()) {}

Student::Student(const string& name, const string& studentID, const Document& submission)
    : name(name), studentID(studentID), submission(submission) {}

void Student::setName(const string& name) {
    this->name = name;
}

string Student::getName() const {
    return name;
}

void Student::setStudentID(const string& id) {
    this->studentID = id;
}

string Student::getStudentID() const {
    return studentID;
}

void Student::setSubmission(const Document& doc) {
    this->submission = doc;
}

Document Student::getSubmission() const {
    return submission;
}
