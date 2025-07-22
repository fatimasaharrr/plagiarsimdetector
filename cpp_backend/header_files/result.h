#ifndef RESULT_H
#define RESULT_H

#include <string>

using namespace std;

class Result {
private:
    int studentIndex1;
    int studentIndex2;
    double similarityScore;

public:
    Result();
    Result(int s1, int s2, double score);

    void setStudentIndices(int s1, int s2);
    void setScore(double score);

    int getStudentIndex1() const;
    int getStudentIndex2() const;
    double getScore() const;

    string toString() const;
};

#endif // RESULT_H
