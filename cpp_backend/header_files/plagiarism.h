#ifndef PLAGIARISMDETECTOR_H
#define PLAGIARISMDETECTOR_H

#include <vector>
#include <utility>
#include "Student.h"
#include "Result.h"

using namespace std;

class PlagiarismDetector {
private:
    vector<Student> students;
    vector<Result> results;

public:
    PlagiarismDetector();

    void addStudent(const Student& student);
    vector<Student> getStudents() const;

    vector<Result> getResults() const;

    void loadFromPythonScores(const vector<pair<int, int>>& studentPairs,
                              const vector<double>& scores);
};

#endif // PLAGIARISMDETECTOR_H
