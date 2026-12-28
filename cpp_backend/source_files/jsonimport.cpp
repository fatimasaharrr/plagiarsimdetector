#include "../header_files/jsonimport.h"
#include "json.hpp"
#include <fstream>
#include <iostream>

using json = nlohmann::json;

std::vector<std::tuple<int, int, double>> JSONImport::importSimilarityScores(const std::string& filename) {
    std::vector<std::tuple<int, int, double>> results;

    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        std::cerr << "Error opening similarity_scores.json\n";
        return results;
    }

    json data;
    try {
        inFile >> data;
        for (const auto& item : data) {
            results.emplace_back(item.at("student1").get<int>(),
                                 item.at("student2").get<int>(),
                                 item.at("score").get<double>());
        }
    } catch (const std::exception& error) {
        std::cerr << "Invalid similarity results: " << error.what() << '\n';
        results.clear();
    }

    return results;
}
