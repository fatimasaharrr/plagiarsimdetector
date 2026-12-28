#include <iostream>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <tuple>
#include <utility>
#include <vector>
#include "../header_files/document.h"
#include "../header_files/student.h"
#include "../header_files/result.h"
#include "../header_files/jsonexport.h"
#include "../header_files/jsonimport.h"
#include "../header_files/plagiarism.h"

static bool readFileContent(const std::string& filePath, std::string& content) {
    std::ifstream file(filePath);
    if (!file) {
        std::cerr << "Could not open file: " << filePath << '\n';
        return false;
    }
    std::ostringstream buffer;
    buffer << file.rdbuf();
    content = buffer.str();
    return true;
}

int main() {
    std::string path1;
    std::string path2;
    std::cout << "Enter path to first text file: ";
    std::getline(std::cin, path1);
    std::cout << "Enter path to second text file: ";
    std::getline(std::cin, path2);

    std::string content1;
    std::string content2;
    if (!readFileContent(path1, content1) || !readFileContent(path2, content2)) {
        return 1;
    }

    PlagiarismDetector detector;
    detector.addStudent(Student(path1, "1", Document(path1, content1)));
    detector.addStudent(Student(path2, "2", Document(path2, content2)));

    exportDocumentsToJSON(detector.getStudents(), "documents.json");
    const int exitCode = std::system(
        "python ../plagiarisimFrontend/plagiarism_detector.py documents.json similarity_scores.json"
    );
    if (exitCode != 0) {
        std::cerr << "Could not run the Python detector. Install requirements and ensure Python is on PATH.\n";
        return 1;
    }

    const auto importedResults = JSONImport::importSimilarityScores("similarity_scores.json");
    if (importedResults.empty()) {
        std::cerr << "No comparison results were loaded. Check the input documents.\n";
        return 1;
    }

    std::vector<std::pair<int, int>> pairs;
    std::vector<double> scores;
    for (const auto& item : importedResults) {
        pairs.emplace_back(std::get<0>(item), std::get<1>(item));
        scores.push_back(std::get<2>(item));
    }
    detector.loadFromPythonScores(pairs, scores);

    std::cout << "\nSimilarity result\n";
    for (const Result& r : detector.getResults()) {
        std::cout << path1 << " vs " << path2 << ": "
                  << std::fixed << std::setprecision(2) << r.getScore() * 100 << "%\n";
    }
    return 0;
}
