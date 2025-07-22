#include "../header_files/JSONImport.h"
#include "json.hpp"
#include <fstream>
#include <iostream>
#include "../header_files/jsonimport.h"

using json = nlohmann::json;

std::vector<std::tuple<int, int, double>> JSONImport::importSimilarityScores(const std::string& filename) {
    std::vector<std::tuple<int, int, double>> results;

    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        std::cerr << "❌ Error opening similarity_scores.json\n";
        return results;
    }

    json data;
    inFile >> data;

    for (const auto& item : data) {
        int student1 = item["student1"];
        int student2 = item["student2"];
        double score = item["score"];
        results.emplace_back(student1, student2, score);
    }

    return results;
}
