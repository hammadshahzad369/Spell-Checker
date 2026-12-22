# Mini Spell-Checker & Text Statistics

A console tool that loads a dictionary, checks a plain-text document against it, flags unknown words, suggests close corrections, and reports text statistics (word count, sentence count, word frequencies).

---

## Overview

Checking spelling and counting words by hand is slow and inconsistent. This tool helps students, teachers and writers find likely spelling mistakes and understand their text.

**Scope:** English plain text; spelling only, not grammar. Unknown does not always mean wrong, so the tool **suggests** corrections and never replaces words on its own.

### Example

```
Input:  I am a studnt. I study computr science at NASA.

studnt   ->  student
computr  ->  computer
NASA     skipped (all caps)

Words: 10   Sentences: 2   Unknown: 2   Caps: 1
Report saved to report.html
```

## Features

- Load a dictionary file and a text document
- Split text into words, handling punctuation, apostrophes, hyphens and numbers
- Look up each word in a **sorted dictionary using binary search**
- Flag unknown words and suggest up to 5 matches that are **one edit away** (swap, delete, insert, replace), likeliest first
- **Standard American English dictionary**: 53,258 common words, names and places from SCOWL (see `data/dictionary.txt` below)
- Report word count, sentence count, unknown-word count and a word frequency table
- **Assigned twist (T2): ignore all-caps words** such as `NASA`, `CPU`, `HTML`. They are not spell-checked but still count in the statistics.
- Handle bad input safely: empty or missing files, unsorted or duplicate dictionary words, words with no close match
- Save `report.html`: the document with unknown words underlined (hover for suggestions), plus the statistics and frequency table
- Console menu with input validation (or run directly with two file names)
- **Browser version**: the same C++ code compiled to WebAssembly, with a typing box and file pickers (see below)

## Domain rules (from the Week 1 study)

| Rule | Decision |
|---|---|
| Capital letters | Skip all-caps words (T2). Check all other words case-insensitively. |
| Word boundaries | Strip surrounding punctuation, keep internal apostrophes (`don't`), split hyphenated words. |
| Numbers | Numeric tokens (`42`, `3.14`, `1,000`) are not spell-checked. |
| Sentences | `.` `!` `?` end a sentence (a run like `...` counts once). A full stop only counts if the next word starts with a capital or a digit, or the line ends, so `e.g.` is not a sentence end. Known limit: `Mr. Smith` counts as two. |
| Corrections | Suggest only; never auto-replace. |
| Names | Common names and places (`Ahmed`, `Sara`, `Lahore`) are in the dictionary, so they pass in any position and with or without a capital. A capital letter alone never makes a word correct: `I study Computr science` still flags `Computr`. A rare name that is close to a real word can still be underlined. |
| No close match | A word not in the dictionary with no word one edit away is not underlined (it is likely a name or a rare word); it is counted as "No close match". Only words with suggestions are underlined and counted as unknown. |

**Assumptions:** the document is mainly English; the dictionary has common English words; input is plain text; all-caps words stay in the statistics.

## Technical constraints

Built with the course's allowed toolkit: `iostream`, `fstream`, `string`, arrays, `struct`, functions and pointers. No classes, no STL containers (`vector`, `map`), no templates or lambdas. The dictionary and frequency table are built on plain arrays. Character checks (`isUpperLetter`, `isDigitChar`, ...) are written by hand because `<cctype>` is not on the allowed list.

## Project plan (3 stages)

| Week | Stage | What we present | Status |
|---|---|---|---|
| 1 | Assignment 2: Domain Study | Problem, users, rules, twist, edge cases. No code. | ✅ Done |
| 2 | Assignment 3: Solution Design | Data structures, function list, flowcharts, file formats, test plan | ✅ Done |
| 3 | Final Project | Running program (live demo) + viva | 🔄 In progress |

## Project structure

```
Spell-Checker/
├── README.md
├── docs/            AI use log (design notes, flowcharts, test plan)
├── data/
│   ├── dictionary.txt   American English, one lowercase word per line
│   ├── SCOWL-COPYRIGHT.txt  licence of the word list
│   └── sample.txt       example document to check
├── src/
│   └── main.cpp
├── web/
│   ├── index.html       browser page: typing box, file pickers, output and report
│   └── spellcheck.js    src/main.cpp compiled to WebAssembly (generated)
├── tools/
│   └── make-dictionary.sh  rebuilds data/dictionary.txt from SCOWL
└── build-web.sh     rebuilds web/spellcheck.js from src/main.cpp
```

## Build and run

```bash
g++ -std=c++17 -Wall -o spellcheck src/main.cpp
./spellcheck data/dictionary.txt data/sample.txt   # check once
./spellcheck                                       # menu mode
```

On Windows, run `spellcheck.exe` instead of `./spellcheck`. Each check writes `report.html` in the current folder; open it in a browser.

## Run in the browser

1. Open `web/index.html` in Chrome, Edge or Firefox (double-click it; no server or install needed).
2. **Type or paste text** in the box. It is checked as you type: wrong words get a **red underline**. Click on a red word (or point at it) to see up to 5 suggestions; click one to replace the word. The statistics (words, sentences, unknown words, caps skipped) and the list of unknown words appear right under the box.
3. Or pick a **document to check** (for example `data/sample.txt`) and click **Check document**. Its statistics and unknown words appear right under the button.
4. Further down, the page shows everything the C++ program printed and the `report.html` it wrote (with the word frequency table).
5. The built-in American English dictionary is used by default; choose **My own file** to use another dictionary. **Download report.html** saves the report.

**How it works.** `src/main.cpp` is compiled, unchanged, to WebAssembly with [Emscripten](https://emscripten.org). `data/dictionary.txt` is packed into `spellcheck.js` as `/dictionary.txt`. Typed text is saved as `typed-text.txt` (or a chosen file is copied) into the program's in-memory folder, and the page calls `main` exactly like `spellcheck <dictionary> <document>` on the command line. The red underlines in the typing box come from the `<span class="wrong">` marks the C++ program writes into `report.html`: the page shows that marked-up text exactly under the transparent typing box, and reads the suggestions and statistics from the program's output. All loading, checking, suggestions and statistics run in the C++ code; the JavaScript in `index.html` only collects the text and shows the results. Nothing is uploaded: everything stays on your computer.

**Rebuilding after a change to `src/main.cpp` or `data/dictionary.txt`.** Install Emscripten, then run `./build-web.sh` and commit the new `web/spellcheck.js`. The flags are explained in the script.

## The dictionary

`data/dictionary.txt` holds **53,258 American English words, names and places** taken from [SCOWL](http://wordlist.aspell.net/) (Spell Checker Oriented Word Lists, release 2020.12.07), the word lists behind the `en_US` dictionaries of Hunspell and Aspell. `tools/make-dictionary.sh` builds it so it follows our file rules:

- `english-*` and `american-*` word lists at size 40 and below (common words, including plurals and verb forms)
- SCOWL's name and capitalised-word lists (people, places, months) up to size 50, without 1-2 letter entries (mostly abbreviations), plus `tools/names-extra.txt`: about 220 common Pakistani first names, family names, cities and titles (`Mr`, `Dr`) that SCOWL lacks, listed by us
- under our 60,000-word limit (`MAX_WORDS`, raised from the A3 value of 50,000 to fit the names)
- one word per line, lowercase, letters and an inner apostrophe only
- contractions kept (`don't`, `it's`), possessives left out (`apple's`), single letters dropped except `a` and `i`
- sorted in byte order (`LC_ALL=C`), which is how C++ compares strings, so `binarySearch` works and `loadDictionary`'s order check passes; no duplicates
- every word of our earlier 47-word dictionary is kept

Limits: rarer words (size 50 and up), uncommon names and all possessives are not in the list, so they show as unknown (or as "no close match" when no word is one edit away). The SCOWL licence is in `data/SCOWL-COPYRIGHT.txt`.

## Changes from the A3 design

The structures (`dict[]`, `WordFreq freq[]`, `Stats`) and the A3 functions are unchanged. Functions added since A3, and why:

| Function | Why it was added |
|---|---|
| `tryCandidate` | The four suggestion loops (swap, delete, insert, replace) all do the same check: is it a real word, is there room, is it new. One helper avoids writing that four times. |
| `Stats.noMatch` | Users saw red underlines on words with no suggestion. `checkWord` now reports these as "no close match" without underlining them. (An earlier rule that skipped every capitalised word inside a sentence as a name was removed: it hid mistakes like `Computr`. Names are now handled by the dictionary.) |
| `MAX_WORDS` 50,000 → 60,000 | Room for the names and places added to the dictionary. |
| `struct Candidate`, ranking in `findSuggestions` | With a large dictionary, the first 5 words found were often poor (`teh` gave `eh` first, `leter` never reached `letter`). Now up to 40 one-edit words are collected and scored: 3 for a swap or a double-letter slip, 1 for other edits, +1 if the first letter matches. An insertion sort puts the best 5 first. The order of the loops changed to swap, delete, insert, replace. |
| `checkWord` | Keeps `processText` short: `processText` splits lines into tokens, `checkWord` handles one token. It also returns the token as HTML for the report. |
| `isUpperLetter`, `isLowerLetter`, `isDigitChar`, `isLetterOrDigit`, `isSpaceChar` | Replace `<cctype>`, which is not on the allowed list. |
| `htmlEscape`, `writeHtmlStart`, `writeHtmlEnd` | Write `report.html` (interface Tier 2: the C++ program exports an HTML report). |
| `checkDocument`, `readChoice` | Console menu: run one check, and read a valid menu choice. |

**Browser version.** No C++ code was changed for it, so the A3 structures, functions and rules all still apply. It adds `web/index.html` (the page), `web/spellcheck.js` (the compiled program) and `build-web.sh`. The page reuses quick mode (`main` with two file names), so the console menu is simply not used in the browser.

## Team

- Hasan Abdullah
- Hammad Shahzad

## AI use

Per the course policy, any AI help (explanations, debugging hints, drafting this README) is recorded in `docs/AI_USE_LOG.md`.
