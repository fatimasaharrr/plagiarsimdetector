#include "../header_files/JSONExport.h"
#include "json.hpp"
#include <fstream>
#include <iostream>

using json = nlohmann::json;
using namespace std;

void exportDocumentsToJSON(const vector<Student>& students, const string& filename) {
    json j_array = json::array();

    for (size_t i = 0; i < students.size(); ++i) {
        json doc_json;
        doc_json["id"] = static_cast<int>(i);
        doc_json["name"] = students[i].getName();
        doc_json["content"] = students[i].getSubmission().getContent();
        j_array.push_back(doc_json);
    }

    ofstream file(filename);
    if (!file) {
        cerr << "❌ Error: Cannot write to file " << filename << endl;
        return;
    }

    file << j_array.dump(4);
    file.close();

    cout << "✅ Exported documents to " << filename << endl;
}
