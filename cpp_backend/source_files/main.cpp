#include <iostream>
#include <cstdlib>
#include <tuple>
#include <utility>
#include <vector>
#include "../header_files/document.h"
#include "../header_files/student.h"
#include "../header_files/result.h"
#include "../header_files/jsonimport.h"
#include "../header_files/plagiarism.h"

int main() {
    PlagiarismDetector detector;
    const int exitCode = std::system(
        "python ../plagiarisimFrontend/plagiarism_detector.py ../data/sample_documents.json similarity_scores.json"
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

    std::cout << "\nC++ demo: Python similarity results\n";
    for (const Result& r : detector.getResults()) {
        std::cout << r.toString() << std::endl;
    }
    return 0;
}
