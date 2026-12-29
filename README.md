# ResumeTailor (Qt 6 / QML / C++)

A lightweight Windows desktop application built with **Qt 6**, **QML**, and **C++** that imports `.docx` resumes, compares them against a target Job Description (JD) using the **Gemini API**, suggests targeted improvements without fabricating experience, and exports the tailored result to PDF.

---

## Features

- **Import `.docx` Resumes:** Parses Word documents directly into editable plain text.
- **Job Description Comparison:** Paste any target JD alongside your resume in a split-pane UI.
- **Custom User Goals (Optional):** Add specific instructions (e.g., *"Highlight C++/Qt leadership"*, *"Shorten bullets"*, *"Focus on ATS keywords"*) and press **Enter** or click **Apply Request**.
- **Local Duplicate & Similarity Check:** Normalizes text and calculates word overlap (Jaccard similarity) locally in C++ *before* making an API call—catching identical pastes, high similarity, and copied lines instantly to save API quota.
- **Strict JSON-Based AI Suggestions:** Uses Gemini to return structured, checkbox-driven edits (`original` → `suggested` with a short `reason`) plus matched/missing keywords.
- **Selective Editing & PDF Export:** Review each suggestion, check only the edits you want to keep, and export a clean tailored PDF.
- **Live Busy Indicator:** Shows an inline spinner and status bar updates while analysis is running.

---

## Architecture & How It Works

```text
Main.qml (UI Layer)
   │  ▲
   │  │ signals / properties (busy, status, editsModel)
   ▼  │
ResumeController (C++ Orchestrator)
   ├── Local Text Normalization & Similarity Check (QRegularExpression / QSet)
   ├── GeminiClient (QNetworkAccessManager → REST POST → JSON response)
   ├── EditListModel (QAbstractListModel driving QML checkboxes/diffs)
   └── DocxParser / PdfExporter
```

### 1. UI Layer (`Main.qml`)
- **Top Bar:** Displays the app title, a `BusyIndicator` tied to `resumeCtrl.busy`, and action buttons (**Import .docx**, **Analyze**, **Export PDF**).
- **Left Pane (`SplitView`):**
  - Editable `TextArea` for the imported/pasted **Resume**.
  - Editable `TextArea` for the **Job Description**.
  - Optional **"What do you need?"** `TextField` paired with an **Apply Request** button (`onAccepted` and `onClicked` both trigger `resumeCtrl.analyze(...)`).
- **Right Pane:** Renders the list of suggested edits returned by Gemini so the user can review and select which changes to apply.

### 2. Local Pre-Analysis (`src/ResumeController.cpp`)
Before calling the network, `ResumeController::analyze(...)` runs three checks:
1. **API Key Verification:** Reads `GEMINI_API_KEY` from `QProcessEnvironment::systemEnvironment()`.
2. **Exact & Jaccard Similarity Check:** Strips punctuation/extra whitespace, lowercases both inputs, and computes word-set overlap. If inputs are identical or ≥85% similar, analysis stops immediately with a status warning.
3. **Copied-Line Detection:** Compares non-trivial lines (≥25 characters) between the resume and JD and reports the count of matching lines in the status bar before continuing.

### 3. Gemini API Client (`src/GeminiClient.cpp`)
- Sends an asynchronous HTTPS `POST` request via `QNetworkAccessManager` to:
  ```text
  https://generativelanguage.googleapis.com/v1beta/models/<MODEL>:generateContent?key=<API_KEY>
  ```
- Keeps the **JSON output schema locked** inside `systemInstruction` so user-provided goals never break the C++ JSON parser.
- Passes the `USER GOAL` (falling back to a default ATS/alignment goal if blank), `RESUME`, and `JOB DESCRIPTION` in the user prompt.
- Uses `maxOutputTokens` to keep responses fast and concise.
- Expected JSON response format:
  ```json
  {
    "summary_feedback": "1-2 sentences on overall fit and the biggest improvement opportunity",
    "matched_keywords": ["C++", "Qt"],
    "missing_keywords": ["CMake"],
    "edits": [
      {
        "section": "Experience",
        "original": "exact snippet from the resume",
        "suggested": "improved phrasing aligned with the JD",
        "reason": "why this improves alignment"
      }
    ]
  }
  ```

---

## Project Setup (Qt Creator / Windows)

### Prerequisites
- **Windows 10/11**
- **Qt 6** (tested with Qt 6.10) with **Quick**, **Controls2**, and **Network** modules
- **CMake** and a compatible C++17+ compiler (MSVC or MinGW)
- A **Gemini API key** from [Google AI Studio](https://aistudio.google.com/apikey)

### Setting `GEMINI_API_KEY`
> **Never hardcode your API key in source files or commit it to Git.**

#### Option A: Inside Qt Creator (Recommended for development)
1. Click **Projects** on the left sidebar.
2. Select **Run Settings** (or **Run** under your active Desktop kit).
3. Scroll to **Environment** (expand **Details** if collapsed).
4. Click **Add** and set:
   - **Variable:** `GEMINI_API_KEY`
   - **Value:** `<your-api-key>`
5. Rebuild and run the app.

#### Option B: Windows Environment Variable (System-wide)
1. Press `Win`, search **Edit the system environment variables**, and open it.
2. Click **Environment Variables...** → under **User variables**, click **New...**.
3. Set `GEMINI_API_KEY` to your key, click **OK**, and **restart Qt Creator**.

### Checking Which Models Your Key Supports
If you encounter a `404` or `does not support` error, open this URL in a browser (replace `YOUR_API_KEY`):
```text
https://generativelanguage.googleapis.com/v1beta/models?key=YOUR_API_KEY
```
Pick a model that lists `"generateContent"` under `supportedGenerationMethods` (for example, `gemini-2.5-flash-lite` or `gemini-3.5-flash-lite` depending on availability) and update `model` in `src/GeminiClient.cpp`.

---

## Troubleshooting

| Issue | Likely Cause | Fix |
| :--- | :--- | :--- |
| `GEMINI_API_KEY environment variable is not set` | Variable missing from Qt Creator's Run Environment | Add it under **Projects → Run Settings → Environment**, not Output/Command-line parameters. |
| `429 RESOURCE_EXHAUSTED` | Free-tier RPM/TPM/RPD limit hit | Wait ~60 seconds for per-minute limits, switch to a Flash-Lite model with higher daily quota, or wait for the daily reset (**midnight Pacific Time / 1:30 PM IST in winter**). |
| `does not support` / `400` error | Unsupported field in `generationConfig` | Remove optional fields like `thinkingConfig`, `temperature`, or `responseMimeType` and keep only `maxOutputTokens`. |
| Slow analysis | Heavy model or large output | Use a Flash/Flash-Lite model and keep the prompt capped at the top 5–6 edits. |

---

## Planned / Alternative Modes
- **Local LLM (Ollama):** Point `GeminiClient.cpp` to `http://localhost:11434/api/chat` with `"format": "json"` for 100% offline, zero-cost analysis with no API keys or rate limits.
- **Copy Prompt / Paste JSON Mode:** Format the resume + JD + goal onto the clipboard for use in any web chat, then paste the returned JSON back into the app.