"""Compare a collection of text submissions with TF-IDF cosine similarity."""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path
from typing import Any

from sklearn.feature_extraction.text import TfidfVectorizer
from sklearn.metrics.pairwise import cosine_similarity


def load_documents(path: Path) -> list[dict[str, Any]]:
    """Load and validate the JSON list of documents."""
    try:
        with path.open("r", encoding="utf-8") as source:
            documents = json.load(source)
    except OSError as exc:
        raise ValueError(f"Could not read input file '{path}': {exc}") from exc
    except json.JSONDecodeError as exc:
        raise ValueError(f"Input file '{path}' is not valid JSON: {exc}") from exc

    if not isinstance(documents, list):
        raise ValueError("The input JSON must be a list of document objects.")

    document_ids: set[int] = set()
    for index, document in enumerate(documents):
        if not isinstance(document, dict) or not isinstance(document.get("content"), str):
            raise ValueError(f"Document {index + 1} must be an object with string 'content'.")
        document.setdefault("id", index)
        document.setdefault("name", f"Document {index + 1}")
        if not isinstance(document["id"], int) or isinstance(document["id"], bool):
            raise ValueError(f"Document {index + 1} must have an integer 'id'.")
        if document["id"] in document_ids:
            raise ValueError(f"Document IDs must be unique (duplicate ID: {document['id']}).")
        document_ids.add(document["id"])
        if not isinstance(document["name"], str):
            raise ValueError(f"Document {index + 1} must have a string 'name'.")

    return documents


def compare_documents(documents: list[dict[str, Any]]) -> list[dict[str, Any]]:
    """Return every unique document pair and its cosine similarity (0 to 1)."""
    if len(documents) < 2:
        return []

    texts = [document["content"] for document in documents]
    try:
        matrix = TfidfVectorizer().fit_transform(texts)
    except ValueError as exc:
        if "empty vocabulary" in str(exc).lower():
            raise ValueError("No usable words were found. Add more text to the documents.") from exc
        raise

    similarities = cosine_similarity(matrix)
    results = []
    for first in range(len(documents)):
        for second in range(first + 1, len(documents)):
            results.append(
                {
                    "student1": documents[first]["id"],
                    "name1": documents[first]["name"],
                    "student2": documents[second]["id"],
                    "name2": documents[second]["name"],
                    "score": round(float(similarities[first, second]), 6),
                }
            )
    return sorted(results, key=lambda result: result["score"], reverse=True)


def write_results(results: list[dict[str, Any]], path: Path) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", encoding="utf-8") as destination:
        json.dump(results, destination, indent=2, ensure_ascii=False)
        destination.write("\n")


def main() -> int:
    project_root = Path(__file__).resolve().parents[1]
    parser = argparse.ArgumentParser(
        description="Compare text documents using TF-IDF and cosine similarity."
    )
    parser.add_argument(
        "input",
        nargs="?",
        type=Path,
        default=project_root / "data" / "sample_documents.json",
        help="JSON file containing a list of documents (default: data/sample_documents.json)",
    )
    parser.add_argument(
        "output",
        nargs="?",
        type=Path,
        default=project_root / "similarity_scores.json",
        help="where to write the JSON results (default: similarity_scores.json)",
    )
    args = parser.parse_args()

    try:
        documents = load_documents(args.input)
        results = compare_documents(documents)
        write_results(results, args.output)
    except (ValueError, OSError) as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 1

    print(f"Compared {len(documents)} documents ({len(results)} pairs).")
    if results:
        print("\nSimilarity results (highest first)")
        print("-" * 68)
        for result in results:
            percent = result["score"] * 100
            print(f"{result['name1']}  vs  {result['name2']}   {percent:6.2f}%")
    else:
        print("Add at least two documents to see pairwise results.")
    print(f"\nJSON results saved to: {args.output.resolve()}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
