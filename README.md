# Plagiarism Detector

**A small, explainable text similarity demo built with Python, scikit-learn, and C++.**

This project compares a set of text submissions with TF-IDF and cosine similarity. It prints every unique pair, ranks the closest matches first, and saves machine-readable JSON results. A C++ demo can also launch the Python analyzer and display the scores.

> Similarity is a review signal, not proof of plagiarism. This demo does not search the web, understand meaning, or make academic-integrity decisions.

## Demo

The included sample compares three short submissions. One pair shares several concepts and phrases; the third document is about a different topic. Results are shown as percentages from 0% to 100%.

## Quick start

You need Python 3.10 or newer.

```powershell
cd plagiarisimFrontend
python -m venv .venv
.\.venv\Scripts\Activate.ps1
python -m pip install -r ..\requirements.txt
python plagiarism_detector.py
```

The default run reads `data/sample_documents.json` and writes `similarity_scores.json` in the project folder. You can give your own input and output paths too:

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

## How it works

1. Scikit-learn turns each document into a TF-IDF vector, giving more weight to words that help distinguish one document from the rest.
2. Cosine similarity compares each pair of vectors. A score closer to 1 means the word patterns are more alike.
3. The program sorts the pairs by score and writes them to JSON for other tools to use.

This is a lightweight lexical baseline. It can miss paraphrases and can score common phrasing as similar. Review the source documents and context before drawing conclusions.

## C++ demo (Windows)

The Visual Studio solution is `plagiarisim detector.sln`. Open it with Visual Studio 2022 and install the **Desktop development with C++** workload. Install Python dependencies using the Quick start above, then set `plagiarisimBackend` as the startup project and run the x64 configuration. The console asks for paths to two text files, reads them, passes their contents to the Python analyzer, and prints the similarity score. Use full paths if your files are outside the project folder.

You can also run the analyzer directly by passing its script path from another working directory; Visual Studio is only needed for the C++ demo.

## Project layout

```text
data/sample_documents.json          Sample submissions
plagiarisimFrontend/                Python analyzer
cpp_backend/                        C++ model and Visual Studio project
requirements.txt                    Python dependency
similarity_scores.json              Generated output (not committed)
```

## Current limits

- Compares only the documents you provide; it does not crawl websites or search a database.
- Uses word-level TF-IDF, so it is sensitive to vocabulary and shared boilerplate.
- Intended as a learning/demo project, not as a production academic-integrity system.

## Third-party code

The vendored `nlohmann/json.hpp` header identifies itself as MIT licensed in its SPDX header. Scikit-learn is installed from PyPI; see its project for its license and notices.

## License

No license has been selected for this project yet. Until a license is added, GitHub visitors can view the code but do not receive a general license to reuse or redistribute it. Choose a license before inviting reuse or outside contributions.
