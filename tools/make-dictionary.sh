#!/bin/sh
# Build data/dictionary.txt from SCOWL (Spell Checker Oriented Word Lists),
# the word lists behind the en_US dictionaries of Hunspell and Aspell.
#   Download: https://sourceforge.net/projects/wordlist/files/SCOWL/2020.12.07/
#   Usage:    sh tools/make-dictionary.sh path/to/scowl-2020.12.07 [old-dictionary.txt]
#
# Rules, so the file matches what loadDictionary() in src/main.cpp expects:
#   - American English: english-* and american-* lists, size 40 and below
#     (common words; size 50 would pass our 50,000-word limit)
#   - one word per line, lowercase, letters and an inner apostrophe only
#   - no possessives (apple's); contractions like don't and it's are kept
#   - single letters dropped, except "a" and "i"
#   - sorted in plain byte order (LC_ALL=C), which is how C++ compares strings,
#     so binarySearch() works; duplicates removed
#   - words in the old dictionary (second argument) are always kept
set -e
SCOWL="$1"
OLD="${2:-/dev/null}"
LEVEL=40
F="$SCOWL/final"

pick() {  # list files of the given kinds at size LEVEL or below
    ls "$F" | grep -E "^(english|american)-($1)\.[0-9]+$" \
        | awk -F. -v L=$LEVEL '$2 <= L { print "'"$F"'/" $0 }'
}
clean() { iconv -f latin1 -t utf-8 | tr 'A-Z' 'a-z' | grep -E "^[a-z]+('[a-z]+)?$"; }

{
    cat $(pick 'words|upper|proper-names') | clean | grep -v "'s$"
    cat $(pick 'contractions') | clean
    # 's contractions are not in SCOWL's contraction list
    printf "%s\n" "he's" "here's" "how's" "it's" "let's" "she's" "that's" \
        "there's" "what's" "when's" "where's" "who's" "why's"
    cat "$OLD"
} | tr -d '\r' | grep -vE '^[b-hj-z]$' | grep -v '^$' | LC_ALL=C sort -u > data/dictionary.txt

wc -l data/dictionary.txt
