# Python to C++ Code Porting & Performance Benchmarking with LLMs

An LLM-powered pipeline and interactive Gradio interface that translates compute-heavy Python code into optimized C++ (`main.cpp`), compiles it (`main.exe`), verifies exact output equivalence, and benchmarks execution speedups across both frontier and open-source models.

---

## Key Highlights

- **Up to ~706x Speedup:** Reduced execution time on the reference numerical benchmark from **46.89 s** (Python) down to **0.066 s** (LLM-ported C++) with zero loss in output precision (`3.141592656089`).
- **Frontier vs. Open-Source Comparison:** Evaluates both proprietary frontier models (Gemini) and open-weight reasoning models (`openai/gpt-oss-120b` via Groq) using the same OpenAI-compatible SDK interface.
- **Interactive Gradio UI:** Side-by-side web interface (`gr.Blocks`) for pasting Python code, selecting a target model, and generating C++ code on the fly.
- **Zero-Footprint Cloud Inference:** Runs large open-weight models via Groq's API without consuming local GPU VRAM or SSD storage.

---

## Model Selection Methodology

Models were shortlisted using industry coding and scientific computing benchmarks rather than general chat leaderboards:

- **Frontier & Reasoning Evaluation:** Evaluated on [Artificial Analysis](https://artificialanalysis.ai/leaderboards/models), focusing on **LiveCodeBench** (algorithmic and competitive coding) and **SciCode** (scientific computing and numerical problem-solving) alongside intelligence, latency, and throughput metrics.
- **Open-Source Shortlisting:** Compared open-weight code models on the Hugging Face [Big Code Models Leaderboard](https://huggingface.co/spaces/bigcode/bigcode-models-leaderboard) (HumanEval and MultiPL-E across Python and C++) and Artificial Analysis's **LiveCodeBench** and **SciCode** charts, selecting `openai/gpt-oss-120b` (via Groq with `reasoning_effort="high"`).

---

## Benchmark Results

All implementations were evaluated on the same reference computation (`3.141592656089`) and timed across three consecutive runs on the same local machine:

| Implementation | Model / Workflow | Output | Execution Time | Speedup vs. Python |
| :--- | :--- | :--- | :--- | :--- |
| **Python Baseline** | `run_python(input)` | `3.141592656089` | `46.891362 s` | `1.0x` (Baseline) |
| **Frontier C++ — Run 1** | Gemini (`using_frontier.ipynb`) | `3.141592656089` | `0.129518 s` | `~362x` |
| **Frontier C++ — Run 2** | Gemini (`using_frontier.ipynb`) | `3.141592656089` | `0.104996 s` | `~447x` |
| **Frontier C++ — Run 3** | Gemini (`using_frontier.ipynb`) | `3.141592656089` | `0.122614 s` | `~382x` |
| **Open-Source C++ — Run 1** | `openai/gpt-oss-120b` via Groq (`using_opensource_models.ipynb`) | `3.141592656089` | `0.066396 s` | `~706x` |
| **Open-Source C++ — Run 2** | `openai/gpt-oss-120b` via Groq (`using_opensource_models.ipynb`) | `3.141592656089` | `0.074326 s` | `~631x` |
| **Open-Source C++ — Run 3** | `openai/gpt-oss-120b` via Groq (`using_opensource_models.ipynb`) | `3.141592656089` | `0.067712 s` | `~693x` |

### Summary of Findings
- **Output Equivalence:** Every generated C++ binary produced the exact same 12-decimal output (`3.141592656089`) as the Python baseline.
- **Average Runtime:**
  - **Python Baseline:** `46.891 s`
  - **Frontier C++ (Gemini):** `0.119 s` average (`~394x` speedup)
  - **Open-Source C++ (`openai/gpt-oss-120b`):** `0.069 s` average (`~675x` speedup — roughly `1.7x` faster than the frontier C++ output)

---

## Project Structure

```text
conv_python_to_cpp/
├── using_frontier.ipynb           # Baseline Python benchmark + frontier LLM (Gemini) C++ porting
├── using_opensource_models.ipynb  # Open-source LLM (Groq) C++ porting + Gradio UI
├── system_info.py                 # Local hardware, OS, and compiler inspection helper
├── main.cpp                       # Generated C++ source code produced by the LLM
├── main.exe                       # Compiled C++ binary (ignored in Git)
├── .env                           # API keys for Gemini and Groq (ignored in Git)
├── .env.example                   # Template showing required environment variables
├── .