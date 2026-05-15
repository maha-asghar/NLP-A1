import random
from collections import Counter

# -------------------------
# Load and train model
# -------------------------
with open("corpus.txt", "r", encoding="utf-8") as f:
    text = f.read()

text = text.replace('', ' ')
text = text.replace('\n', ' ')
text = ' '.join(text.split())

text = "<BOS> <BOS> " + text + " <EOT>"
tokens = text.split()

unigrams = Counter(tokens)
bigrams = Counter(zip(tokens[:-1], tokens[1:]))
trigrams = Counter(zip(tokens[:-2], tokens[1:-1], tokens[2:]))

total_tokens = sum(unigrams.values())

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