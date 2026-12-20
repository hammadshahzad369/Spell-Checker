# AI Use Log

Course policy: AI may be used for explanations and debugging hints if each use is logged here.

| Date | What was asked | What was used | What we changed |
|---|---|---|---|
| 2026-12-13 | Draft a README from our project brief and Week 1 slides | README.md structure and wording | Reviewed by the team; member roles still to fill in |
| 2026-12-20 | Review our week 3 code against the course brief and A3 design, then fix what the review found | Claude moved files to `src/` and `data/`, fixed edge cases (decimals, `NASA's`, `e.g.`, duplicate dictionary words), replaced `<cctype>` with hand-written checks, made the C++ program write `report.html`, added the console menu, and updated the README | Team to review each commit and be able to explain every change in the viva |
| 2026-12-20 | Make the C++ checker run in the browser with file pickers for the dictionary and document | Claude compiled `src/main.cpp` unchanged to WebAssembly with Emscripten, wrote `web/index.html` and `build-web.sh`, and added a browser section to the README | Team to try it with our own files and explain in the viva how the page calls `main` |
| 2026-12-20 | Replace our dictionary with a standard American English one, make sure suggestions work, and add a typing box to the browser page | Claude built `data/dictionary.txt` (44,200 words) from SCOWL with `tools/make-dictionary.sh`, added scoring to `findSuggestions` so the likeliest corrections come first, packed the dictionary into the WebAssembly build and added the typing box to `web/index.html` | Team to try misspellings of our own and explain the suggestion scoring in the viva |
| 2026-12-20 | Underline wrong words in red in the typing box, show suggestions on a red word, and show the statistics without scrolling | Claude changed `web/index.html` only: the typed text is shown with the C++ report's marks under a transparent textarea, a box lists suggestions for the red word at the cursor or mouse, and statistics cards appear under the typing box and the document button | Team to try it and explain in the viva how the page reuses the C++ report |
