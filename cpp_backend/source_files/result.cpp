#include "../header_files/Result.h"
#include <sstream>

Result::Result() : studentIndex1(-1), studentIndex2(-1), similarityScore(0.0) {}

Result::Result(int s1, int s2, double score)
    : studentIndex1(s1), studentIndex2(s2), similarityScore(score) {}

void Result::setStudentIndices(int s1, int s2) {
    studentIndex1 = s1;
    studentIndex2 = s2;
}

void Result::setScore(double score) {
    similarityScore = score;
}

int Result::getStudentIndex1() const {
    return studentIndex1;
}

int Result::getStudentIndex2() const {
    return studentIndex2;
}

double Result::getScore() const {
    return similarityScore;
}

string Result::toString() const {
    ostringstream oss;
    oss << "Student " << studentIndex1 << " vs Student " << studentIndex2
        << " -> Similarity: " << similarityScore;
    return oss.str();
}

