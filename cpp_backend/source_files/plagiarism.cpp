#include "../header_files/Plagiarism.h"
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

// Dummy implementation – actual similarity would come from Python
void PlagiarismDetector::computePlagiarism() {
    results.clear();

    for (size_t i = 0; i < students.size(); ++i) {
        for (size_t j = i + 1; j < students.size(); ++j) {
            // Dummy score - replace with real logic
            double score = 0.0;  
            Result res(i, j, score);
            results.push_back(res);
        }
    }
}

// Load similarity scores from Python output
void PlagiarismDetector::loadFromPythonScores(const vector<pair<int, int>>& studentPairs,
                                              const vector<double>& scores) {
    results.clear();
    for (size_t i = 0; i < studentPairs.size(); ++i) {
        int s1 = studentPairs[i].first;
        int s2 = studentPairs[i].second;
        double score = scores[i];
        results.push_back(Result(s1, s2, score));
    }
}
