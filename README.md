# Plagiarism Detector

**A console-based text similarity demo that connects C++ file handling with Python NLP tools.**

Choose two `.txt` files, compare their word patterns, and get a similarity score from 0% to 100%. C++ collects and reads the files; Python and scikit-learn calculate the score.

> Similarity is a review signal, not proof of plagiarism. This project compares only the files you provide. It does not search the web, identify copied passages, understand meaning, or make academic-integrity decisions.

## Demo output

This preview comes from a successful run using the included sample files. The score can vary slightly across library versions.

![Plagiarism Detector console output preview](docs/demo-output.svg)

## Quick start

You need Python 3.10 or newer.

```powershell
cd plagiarisimFrontend
python -m venv .venv
.\.venv\Scripts\Activate.ps1
python -m pip install -r ..\requirements.txt
python plagiarism_detector.py
```

The default Python run reads `data/sample_documents.json` and writes `similarity_scores.json` in the project folder. You can give your own JSON input and output paths too:

```powershell
python plagiarism_detector.py ..\data\sample_documents.json .\my-results.json
```

Example output from the included sample:

```text
Compared 3 documents (3 pairs).

Similarity results (highest first)
--------------------------------------------------------------------
Submission A  vs  Submission B    30.14%
Submission B  vs  Submission C     3.35%
Submission A  vs  Submission C     3.20%
```

The input is a JSON list. Each item needs a `content` string; `id` and `name` are optional.

```json
[
  { "id": 1, "name": "Submission A", "content": "Text to compare goes here." },
  { "id": 2, "name": "Submission B", "content": "Another submission goes here." }
]
```

## How C++ and Python work together

1. The C++ console asks for two file paths and reads each text file.
2. C++ writes the two names and contents to a small JSON file.
3. C++ starts the Python analyzer, which reads that JSON file.
4. Python uses scikit-learn to turn the text into TF-IDF vectors and calculate cosine similarity.
5. Python writes the score to JSON; C++ reads it back and displays the result.

This is a lightweight, word-based NLP baseline. TF-IDF gives more weight to words that help distinguish one document from the other; cosine similarity compares the resulting vectors. It can miss paraphrases and can score common phrasing as similar, so review the source documents and context before drawing conclusions.

## C++ demo (Windows)

The Visual Studio solution is `plagiarisim detector.sln`. Open it with Visual Studio 2022 and install the **Desktop development with C++** workload. Install Python 3.10+ and scikit-learn, then set `plagiarisimBackend` as the startup project and run the x64 configuration. The `python` command used by Visual Studio must resolve to an interpreter with scikit-learn installed. The console asks for paths to two text files; use full paths if the files are outside the project folder. UTF-8 text files are recommended.

You can also run the analyzer directly by passing its script path from another working directory; Visual Studio is only needed for the C++ demo.

## Project layout

```text
data/sample_documents.json          Sample submissions
plagiarisimFrontend/                Python analyzer
cpp_backend/                        C++ model and Visual Studio project
requirements.txt                    Python dependency
similarity_scores.json              Generated output (not committed)
```

## Skills and concepts demonstrated

- **C++:** console input, file I/O, classes and objects, JSON export/import, and starting a Python process.
- **Python:** command-line arguments, JSON processing, file handling, input validation, and error reporting.
- **NLP and text analysis:** TF-IDF feature extraction, vector-space representation, cosine similarity, and pairwise document comparison.
- **Cross-language integration:** passing structured data between C++ and Python through JSON.

## Current limits

- Compares only the documents you provide; it does not crawl websites or search a database.
- Uses word-level TF-IDF, so it is sensitive to vocabulary and shared boilerplate.
- Intended as a learning/demo project, not as a production academic-integrity system.

## Third-party code

The vendored `nlohmann/json.hpp` header identifies itself as MIT licensed in its SPDX header. Scikit-learn is installed from PyPI; see its project for its license and notices.

## License

No license has been selected for this project yet. Until a license is added, GitHub visitors can view the code but do not receive a general license to reuse or redistribute it. Choose a license before inviting reuse or outside contributions.
