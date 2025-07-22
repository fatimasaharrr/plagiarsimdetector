# plagiarism_detector.py

import numpy as np
from sklearn.feature_extraction.text import TfidfVectorizer
from sklearn.metrics.pairwise import cosine_similarity
import json

def read_documents(file_path):
    with open(file_path, 'r', encoding='utf-8') as f:
        data = json.load(f)
    return data  # List of dicts: [{"id": 0, "content": "..."}, ...]

def compute_similarity_matrix(documents):
    texts = [doc['content'] for doc in documents]
    vectorizer = TfidfVectorizer().fit_transform(texts)
    similarity_matrix = cosine_similarity(vectorizer)
    return similarity_matrix

def write_results(similarity_matrix, output_path):
    results = []
    num_docs = similarity_matrix.shape[0]
    for i in range(num_docs):
        for j in range(i + 1, num_docs):
            results.append({
                'student1': i,
                'student2': j,
                'score': float(similarity_matrix[i][j])
            })
    with open(output_path, 'w') as f:
        json.dump(results, f, indent=2)

def main():
    input_path = 'documents.json'
    output_path = 'similarity_scores.json'
    documents = read_documents(input_path)
    similarity_matrix = compute_similarity_matrix(documents)
    write_results(similarity_matrix, output_path)

if __name__ == "__main__":
    main()

