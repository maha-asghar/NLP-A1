import random
import pickle
from collections import Counter
import os

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
MODEL_PATH = os.path.join(BASE_DIR, "model.pkl")

with open(MODEL_PATH, "rb") as f:
    model_data = pickle.load(f)

unigrams = model_data["unigrams"]
bigrams = model_data["bigrams"]
trigrams = model_data["trigrams"]
total_tokens = model_data["total_tokens"]

λ1, λ2, λ3 = 0.2, 0.3, 0.5

def interpolated_prob(w1, w2, w3):
    p_tri = trigrams.get((w1, w2, w3), 0) / bigrams.get((w1, w2), 1)
    p_bi = bigrams.get((w2, w3), 0) / unigrams.get(w2, 1)
    p_uni = unigrams.get(w3, 0) / total_tokens
    return λ3*p_tri + λ2*p_bi + λ1*p_uni

def generate_text(prefix="", max_length=100):
    words = ["<BOS>", "<BOS>"] + prefix.split()

    for _ in range(max_length):
        w1, w2 = words[-2], words[-1]
        candidates = list(unigrams.keys())
        probs = [interpolated_prob(w1, w2, w3) for w3 in candidates]

        if sum(probs) == 0:
            break

        next_word = random.choices(candidates, probs)[0]
        words.append(next_word)

        if next_word == "<EOT>":
            break

    return " ".join([w for w in words if w not in ["<BOS>", "<EOT>"]])