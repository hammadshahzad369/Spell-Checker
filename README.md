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
- Flag unknown words and suggest matches that are **one edit away** (insert, delete, replace, swap)
- Report word count, sentence count, unknown-word count and a word frequency table
- **Assigned twist (T2): ignore all-caps words** such as `NASA`, `CPU`, `HTML`. They are not spell-checked but still count in the statistics.
- Handle bad input safely: empty or missing files, unsorted or duplicate dictionary words, words with no close match
- Save `report.html`: the document with unknown words underlined (hover for suggestions), plus the statistics and frequency table
- Console menu with input validation (or run directly with two file names)

## Domain rules (from the Week 1 study)

| Rule | Decision |
|---|---|
| Capital letters | Skip all-caps words (T2). Check all other words case-insensitively. |
| Word boundaries | Strip surrounding punctuation, keep internal apostrophes (`don't`), split hyphenated words. |
| Numbers | Numeric tokens (`42`, `3.14`, `1,000`) are not spell-checked. |
| Sentences | `.` `!` `?` end a sentence (a run like `...` counts once). A full stop only counts if the next word starts with a capital or a digit, or the line ends, so `e.g.` is not a sentence end. Known limit: `Mr. Smith` counts as two. |
| Corrections | Suggest only; never auto-replace. |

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
│   ├── dictionary.txt   one lowercase word per line
│   └── sample.txt       example document to check
└── src/
    └── main.cpp
```

## Build and run

```bash
g++ -std=c++17 -Wall -o spellcheck src/main.cpp
./spellcheck data/dictionary.txt data/sample.txt   # check once
./spellcheck                                       # menu mode
```

On Windows, run `spellcheck.exe` instead of `./spellcheck`. Each check writes `report.html` in the current folder; open it in a browser.

## Changes from the A3 design

The structures (`dict[]`, `WordFreq freq[]`, `Stats`) and the A3 functions are unchanged. Functions added since A3, and why:

| Function | Why it was added |
|---|---|
| `tryCandidate` | The four suggestion loops (delete, swap, replace, insert) all do the same check: is it a real word, is there room, is it new. One helper avoids writing that four times. |
| `checkWord` | Keeps `processText` short: `processText` splits lines into tokens, `checkWord` handles one token. It also returns the token as HTML for the report. |
| `isUpperLetter`, `isLowerLetter`, `isDigitChar`, `isLetterOrDigit`, `isSpaceChar` | Replace `<cctype>`, which is not on the allowed list. |
| `htmlEscape`, `writeHtmlStart`, `writeHtmlEnd` | Write `report.html` (interface Tier 2: the C++ program exports an HTML report). |
| `checkDocument`, `readChoice` | Console menu: run one check, and read a valid menu choice. |

## Team

- Hasan Abdullah
- Hammad Shahzad

## AI use

Per the course policy, any AI help (explanations, debugging hints, drafting this README) is recorded in `docs/AI_USE_LOG.md`.
