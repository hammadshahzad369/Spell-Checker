# Mini Spell-Checker & Text Statistics

**PSPF Semester Project 18** · Problem Solving & Programming Fundamentals · C++ (procedural)

A console tool that loads a dictionary, checks a plain-text document against it, flags unknown words, suggests close corrections, and reports text statistics (word count, sentence count, word frequencies).

> **Status:** Week 1 (Domain Study) done · Week 2 (Solution Design) in progress · Week 3 (Final Project) not started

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

Words: 10   Sentences: 2   Unknown: 2   All-caps skipped: 1
```

## Features

- Load a dictionary file and a text document
- Split text into words, handling punctuation, apostrophes, hyphens and numbers
- Look up each word in a **sorted dictionary using binary search**
- Flag unknown words and suggest matches that are **one edit away** (insert, delete, replace, swap)
- Report word count, sentence count, unknown-word count and a word frequency table
- **Assigned twist (T2): ignore all-caps words** such as `NASA`, `CPU`, `HTML`. They are not spell-checked but still count in the statistics.
- Handle bad input safely: empty or missing files, words with no close match

## Domain rules (from the Week 1 study)

| Rule | Decision |
|---|---|
| Capital letters | Skip all-caps words (T2). Check all other words case-insensitively. |
| Word boundaries | Strip surrounding punctuation, keep internal apostrophes (`don't`), split hyphenated words. |
| Numbers | Purely numeric tokens are not spell-checked. |
| Corrections | Suggest only; never auto-replace. |

**Assumptions:** the document is mainly English; the dictionary has common English words; input is plain text; all-caps words stay in the statistics.

## Technical constraints

Built with the course's allowed toolkit: `iostream`, `fstream`, `cstring`, `string`, `cstdlib`, `ctime`, `iomanip`, arrays, `struct`, functions and pointers. No classes, no STL containers (`vector`, `map`), no templates or lambdas. The dictionary and frequency table are built on plain arrays.

## Project plan (3 stages)

| Week | Stage | What we present | Status |
|---|---|---|---|
| 1 | Assignment 2: Domain Study | Problem, users, rules, twist, edge cases. No code. | ✅ Done |
| 2 | Assignment 3: Solution Design | Data structures, function list, flowcharts, file formats, test plan | 🔄 In progress |
| 3 | Final Project | Running program (live demo) + viva | ⏳ Planned |

## Planned structure

```
Spell-Checker/
├── README.md
├── docs/            design notes, flowcharts, test plan, AI use log
├── data/
│   ├── dictionary.txt   one lowercase word per line
│   └── sample.txt       example document to check
└── src/
    └── main.cpp
```

## Build and run

Code is not written yet. Once `src/main.cpp` exists:

```bash
g++ -std=c++17 -Wall -o spellcheck src/main.cpp
./spellcheck data/dictionary.txt data/sample.txt
```

On Windows, run `spellcheck.exe` instead of `./spellcheck`.

## Team

| Member | Role |
|---|---|
| Hasan Abdullah | _to be filled in_ |
| Hammad Shahzad | _to be filled in_ |

## AI use

Per the course policy, any AI help (explanations, debugging hints, drafting this README) is recorded in `docs/AI_USE_LOG.md`.
