from fastapi import FastAPI
from pydantic import BaseModel
from model import generate_text

app = FastAPI(title="Urdu Story Generator")

# Request format
class GenerateRequest(BaseModel):
    prefix: str = ""
    max_length: int = 100

# Response format
class GenerateResponse(BaseModel):
    story: str

@app.post("/generate", response_model=GenerateResponse)
def generate(req: GenerateRequest):
    story = generate_text(
        prefix=req.prefix,
        max_length=req.max_length
    )
    return {"story": story}