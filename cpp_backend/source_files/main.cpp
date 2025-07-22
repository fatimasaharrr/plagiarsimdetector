#include <iostream>
#include <cstdlib> // for system()
#include "../header_files/document.h"
#include "../header_files/Student.h"
#include "../header_files/Result.h"
#include "../header_files/JSONExport.h"
#include "../header_files/JSONImport.h"
#include "../header_files/plagiarism.h"

int main() {
    // 1. Initialize your Plagiarism Detector and Students
    PlagiarismDetector detector;

    // Creating two example documents
    Document doc1("Doc 1", "This is the first document. It has some content.");
    doc1.tokenize(); // Tokenize to prepare for plagiarism detection
    Student student1("Alice", "S101", doc1); // Create a student with a document

    Document doc2("Doc 2", "This document is quite similar to the first one.");
    doc2.tokenize(); // Tokenize
    Student student2("Bob", "S102", doc2); // Another student with a document

    // Add students to the plagiarism detector
    detector.addStudent(student1);
    detector.addStudent(student2);

    // 2. Export documents to JSON (so Python can read it)
    exportDocumentsToJSON(detector.getStudents(), "documents.json");

    
    // 5. Run Python plagiarism detection script
    int result = system("python \"../plagiarisimFrontend/plagiarism_detector.py\"");
   
    if (result != 0) {
        std::cerr << "❌ Error: Python script failed!" << std::endl;
        return 1;
    }



    // 4. Load the similarity results back from the generated JSON file
    std::vector<std::tuple<int, int, double>> importedResults = JSONImport::importSimilarityScores("similarity_scores.json");


    // 5. Print the plagiarism detection results
    for (const Result& r : detector.getResults()) {
        std::cout << r.toString() << std::endl; // Assuming you have a `toString()` method
    }

    return 0;
}
