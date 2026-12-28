#include "../header_files/Plagiarism.h"
#include <algorithm>
#include <iostream>

PlagiarismDetector::PlagiarismDetector() {}

void PlagiarismDetector::addStudent(const Student& student) {
    students.push_back(student);
}

vector<Student> PlagiarismDetector::getStudents() const {
    return students;
}

vector<Result> PlagiarismDetector::getResults() const {
    return results;
}

// Load similarity scores from Python output
void PlagiarismDetector::loadFromPythonScores(const vector<pair<int, int>>& studentPairs,
                                              const vector<double>& scores) {
    results.clear();
    const size_t count = std::min(studentPairs.size(), scores.size());
    for (size_t i = 0; i < count; ++i) {
        int s1 = studentPairs[i].first;
        int s2 = studentPairs[i].second;
        double score = scores[i];
        results.push_back(Result(s1, s2, score));
    }
}
