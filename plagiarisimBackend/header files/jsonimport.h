#ifndef JSONIMPORT_H
#define JSONIMPORT_H

#include <string>
#include <vector>
#include <tuple>

class JSONImport {
public:
    static std::vector<std::tuple<int, int, double>> importSimilarityScores(const std::string& filename);
};

#endif
