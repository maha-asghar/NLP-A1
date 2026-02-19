# updated for longer story generation
from fastapi import FastAPI
from pydantic import BaseModel
from model import generate_story

app = FastAPI(title="Urdu Story Generator")

# -------------------------
# Request format
# -------------------------
class GenerateRequest(BaseModel):
    prefix: str = ""
    max_sentences: int = 5  # Adjustable number of sentences

# -------------------------
# Response format
# -------------------------
class GenerateResponse(BaseModel):
    story: str

# -------------------------
# API endpoint
# -------------------------
@app.post("/generate", response_model=GenerateResponse)
def generate(req: GenerateRequest):
    story = generate_story(prefix=req.prefix, max_sentences=req.max_sentences)
    return {"story": story}