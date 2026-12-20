// Mini Spell-Checker and Text Statistics
// Run:  spellcheck data/dictionary.txt data/sample.txt
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX_WORDS = 50000;   // dictionary size limit
const int MAX_FREQ  = 5000;    // different words we can count
const int MAX_SUGG  = 5;       // suggestions per word
const int MAX_NAMES = 500;     // names we remember in one document

struct WordFreq {
    string word;
    int count;
};

struct Stats {
    int words;
    int sentences;
    int unknown;        // wrong words: underlined, with suggestions
    int capsSkipped;
    int namesSkipped;   // capitalised words inside a sentence
    int noMatch;        // not in the dictionary, no close word either
};

// Our own character checks. <cctype> is not on the course's
// allowed list, and these are simple enough to write by hand.
bool isUpperLetter(char c) { return c >= 'A' && c <= 'Z'; }
bool isLowerLetter(char c) { return c >= 'a' && c <= 'z'; }
bool isDigitChar(char c)   { return c >= '0' && c <= '9'; }
bool isLetterOrDigit(char c) {
    return isUpperLetter(c) || isLowerLetter(c) || isDigitChar(c);
}
bool isSpaceChar(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

// Make every letter lowercase
string toLower(string word) {
    for (int i = 0; i < (int)word.length(); i++)
        if (isUpperLetter(word[i]))
            word[i] = word[i] - 'A' + 'a';
    return word;
}

// Remove punctuation from both ends, keep inner '
string cleanWord(string token) {
    int start = 0;
    int end = (int)token.length() - 1;
    while (start <= end && !isLetterOrDigit(token[start]))
        start++;
    while (end >= start && !isLetterOrDigit(token[end]))
        end--;
    return token.substr(start, end - start + 1);
}

// True if the word is a number: digits, with . or , only between
// digits (so 3.14 and 1,000 are numbers, but 1..2 is not)
bool isNumber(string word) {
    int len = word.length();
    if (len == 0) return false;
    for (int i = 0; i < len; i++) {
        if (isDigitChar(word[i])) continue;
        bool between = (word[i] == '.' || word[i] == ',')
                       && i > 0 && i < len - 1
                       && isDigitChar(word[i - 1])
                       && isDigitChar(word[i + 1]);
        if (!between) return false;
    }
    return true;
}

// Twist T2: 2 or more letters, all capitals.
// We stop at an apostrophe, so NASA's still counts as all caps.
bool isAllCaps(string word) {
    int letters = 0;
    for (int i = 0; i < (int)word.length(); i++) {
        char c = word[i];
        if (c == '\'') break;
        if (isLowerLetter(c)) return false;
        if (isUpperLetter(c)) letters++;
    }
    return letters >= 2;
}

// Return the index of word in dict, or -1 if not found
int binarySearch(const string dict[], int size, string word) {
    int low = 0;
    int high = size - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (dict[mid] == word)
            return mid;
        if (word < dict[mid])
            high = mid - 1;
        else
            low = mid + 1;
    }
    return -1;
}

// Read the dictionary and check that it is in A-Z order
bool loadDictionary(string fileName, string dict[], int &size) {
    ifstream file(fileName.c_str());
    if (!file) {
        cout << "Error: cannot open " << fileName << endl;
        return false;
    }
    size = 0;
    string line;
    while (size < MAX_WORDS && getline(file, line)) {
        string word = toLower(cleanWord(line));
        if (word == "") continue;
        if (size > 0 && word == dict[size - 1]) {
            cout << "Error: dictionary has the word twice: " << word << endl;
            return false;
        }
        if (size > 0 && word < dict[size - 1]) {
            cout << "Error: dictionary is not in A-Z order at: " << word << endl;
            return false;
        }
        dict[size] = word;
        size++;
    }
    if (size == 0) {
        cout << "Error: dictionary is empty" << endl;
        return false;
    }
    return true;
}

// One possible correction and how likely it is
struct Candidate {
    string word;
    int score;
};

const int MAX_CAND = 40;   // corrections we collect before ranking

// Helper: keep the candidate if it is a real word and new.
// Score: 3 for the most common typing slips (two letters swapped,
// a double letter typed once or a letter typed twice), 1 for any
// other single change, +1 if the first letter is unchanged.
void tryCandidate(string cand, int score, string word,
                  const string dict[], int size,
                  Candidate list[], int &count) {
    if (count >= MAX_CAND) return;
    if (binarySearch(dict, size, cand) == -1) return;
    for (int i = 0; i < count; i++)
        if (list[i].word == cand) return;   // already in the list
    if (cand[0] == word[0]) score++;
    list[count].word = cand;
    list[count].score = score;
    count++;
}

// Try all changes that are one edit away, then keep the best 5
int findSuggestions(string word, const string dict[], int size, string sugg[]) {
    Candidate list[MAX_CAND];
    int count = 0;
    int len = word.length();

    // 1. Swap two neighbours: "teh" -> "the"
    for (int i = 0; i + 1 < len; i++) {
        string cand = word;
        char temp = cand[i];
        cand[i] = cand[i + 1];
        cand[i + 1] = temp;
        tryCandidate(cand, 3, word, dict, size, list, count);
    }

    // 2. Delete one letter: "programms" -> "programs"
    for (int i = 0; i < len; i++) {
        bool doubled = i > 0 && word[i] == word[i - 1];
        tryCandidate(word.substr(0, i) + word.substr(i + 1),
                     doubled ? 3 : 1, word, dict, size, list, count);
    }

    // 3. Insert one letter: "leter" -> "letter"
    for (int i = 0; i <= len; i++)
        for (char c = 'a'; c <= 'z'; c++) {
            bool doubled = (i > 0 && word[i - 1] == c)
                           || (i < len && word[i] == c);
            tryCandidate(word.substr(0, i) + c + word.substr(i),
                         doubled ? 3 : 1, word, dict, size, list, count);
        }

    // 4. Replace one letter: "studant" -> "student"
    for (int i = 0; i < len; i++) {
        for (char c = 'a'; c <= 'z'; c++) {
            if (c == word[i]) continue;
            string cand = word;
            cand[i] = c;
            tryCandidate(cand, 1, word, dict, size, list, count);
        }
    }

    // Insertion sort, highest score first. Equal scores keep the
    // order they were found in, so the ranking is predictable.
    for (int i = 1; i < count; i++) {
        Candidate key = list[i];
        int j = i - 1;
        while (j >= 0 && list[j].score < key.score) {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = key;
    }

    int keep = count < MAX_SUGG ? count : MAX_SUGG;
    for (int i = 0; i < keep; i++)
        sugg[i] = list[i].word;
    return keep;
}

// New word: add with count 1. Seen before: count + 1
void addToFrequency(WordFreq freq[], int &freqSize, string word) {
    for (int i = 0; i < freqSize; i++) {
        if (freq[i].word == word) {
            freq[i].count++;
            return;
        }
    }
    if (freqSize < MAX_FREQ) {
        freq[freqSize].word = word;
        freq[freqSize].count = 1;
        freqSize++;
    }
}

// Count . ! ? that end a sentence ("..." counts once).
// A full stop only ends a sentence if the next word starts with a
// capital letter or a digit, or the line ends. So "e.g. this" is one
// sentence. "Mr. Smith" still counts as two: we accept that limit.
int countSentences(string line) {
    int total = 0;
    int len = line.length();
    for (int i = 0; i < len; i++) {
        char c = line[i];
        if (c != '.' && c != '!' && c != '?') continue;
        // the mark must be the last one in a run, like "?!" or "..."
        if (i + 1 < len && !isSpaceChar(line[i + 1])
            && line[i + 1] != '"' && line[i + 1] != ')')
            continue;
        if (c != '.') {
            total++;
            continue;
        }
        // skip closing quotes, brackets and spaces to find the next word
        int j = i + 1;
        while (j < len && (isSpaceChar(line[j])
                           || line[j] == '"' || line[j] == ')'))
            j++;
        if (j == len || isUpperLetter(line[j])
            || isDigitChar(line[j]))
            total++;
    }
    return total;
}

// Make text safe to put inside an HTML page
string htmlEscape(string text) {
    string out = "";
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] == '&')      out += "&amp;";
        else if (text[i] == '<') out += "&lt;";
        else if (text[i] == '>') out += "&gt;";
        else if (text[i] == '"') out += "&quot;";
        else                     out += text[i];
    }
    return out;
}

// True if the token ends a sentence: its last mark (before any
// closing quote or bracket) is . ! or ?
// Titles like "Mr." do not end one, so "Mr. Khan" keeps Khan inside it.
bool endsSentence(string token) {
    string lower = toLower(cleanWord(token));
    if (lower == "mr" || lower == "mrs" || lower == "ms" || lower == "dr"
        || lower == "prof" || lower == "st")
        return false;
    int i = (int)token.length() - 1;
    while (i >= 0 && (token[i] == '"' || token[i] == ')' || token[i] == '\''))
        i--;
    return i >= 0 && (token[i] == '.' || token[i] == '!' || token[i] == '?');
}

// Linear search in the list of names found so far
bool isKnownName(const string names[], int nameCount, string lower) {
    for (int i = 0; i < nameCount; i++)
        if (names[i] == lower) return true;
    return false;
}

// Clean one word, then check it.
// Returns the token as HTML: a wrong word is underlined and its
// suggestions are shown when the mouse is over it.
// atStart is true for the first word of a sentence.
string checkWord(string token, bool atStart, const string dict[], int dictSize,
                 WordFreq freq[], int &freqSize, Stats &stats,
                 string names[], int &nameCount) {
    string word = cleanWord(token);
    if (word == "") return htmlEscape(token);

    stats.words++;
    string lower = toLower(word);
    addToFrequency(freq, freqSize, lower);

    if (isNumber(word)) return htmlEscape(token);   // counted, not checked
    if (isAllCaps(word)) {                          // twist T2
        stats.capsSkipped++;
        cout << word << " skipped (caps)" << endl;
        return htmlEscape(token);
    }
    if (binarySearch(dict, dictSize, lower) != -1)  // correct
        return htmlEscape(token);

    // A capital letter inside a sentence ("my name is Ahmed") means a
    // name. Names are not in the dictionary, so we do not flag them.
    // A name seen once is also skipped at the start of a sentence.
    bool name = isUpperLetter(word[0])
                && (!atStart || isKnownName(names, nameCount, lower));
    if (name) {
        if (!isKnownName(names, nameCount, lower) && nameCount < MAX_NAMES) {
            names[nameCount] = lower;
            nameCount++;
        }
        stats.namesSkipped++;
        cout << word << " skipped (name)" << endl;
        return htmlEscape(token);
    }

    string sugg[MAX_SUGG];
    int count = findSuggestions(lower, dict, dictSize, sugg);

    // No close word: it may be a name or a rare word, so we report it
    // but do not underline it as a mistake
    if (count == 0) {
        stats.noMatch++;
        cout << word << " not in dictionary (no close match)" << endl;
        return htmlEscape(token);
    }

    stats.unknown++;
    string message = "";
    for (int i = 0; i < count; i++) {
        if (i > 0) message += ", ";
        message += sugg[i];
    }
    cout << word << " -> " << message << endl;

    // the word starts at the first letter or digit of the token,
    // so find() gives us the punctuation before and after it
    int start = token.find(word);
    string before = token.substr(0, start);
    string after = token.substr(start + word.length());
    return htmlEscape(before) + "<span class=\"wrong\" title=\""
           + htmlEscape(message) + "\">" + htmlEscape(word) + "</span>"
           + htmlEscape(after);
}

// Read the document line by line and split it into words.
// Each line is also written to the HTML report.
bool processText(string fileName, const string dict[], int dictSize,
                 WordFreq freq[], int &freqSize, Stats &stats,
                 ofstream &html) {
    ifstream file(fileName.c_str());
    if (!file) {
        cout << "Error: cannot open " << fileName << endl;
        return false;
    }
    string line;
    bool atStart = true;    // the next word starts a sentence
    string names[MAX_NAMES];
    int nameCount = 0;
    while (getline(file, line)) {
        stats.sentences += countSentences(line);
        string token = "";
        for (int i = 0; i <= (int)line.length(); i++) {
            // a space, a hyphen or the end of the line ends a word
            if (i == (int)line.length() || isSpaceChar(line[i])
                || line[i] == '-') {
                html << checkWord(token, atStart, dict, dictSize,
                                  freq, freqSize, stats, names, nameCount);
                if (cleanWord(token) != "")
                    atStart = endsSentence(token);
                else if (endsSentence(token))
                    atStart = true;
                if (i < (int)line.length() && line[i] != '\r')
                    html << line[i];      // keep the space or hyphen
                token = "";
            } else {
                token += line[i];
            }
        }
        html << "<br>\n";
    }
    if (stats.words == 0) {
        cout << "Document is empty" << endl;
    }
    return true;
}

// Print the totals and the frequency table
void printReport(Stats stats, const WordFreq freq[], int freqSize) {
    cout << "\nWords: " << stats.words
         << "  Sentences: " << stats.sentences << endl;
    cout << "Unknown: " << stats.unknown
         << "  Caps: " << stats.capsSkipped << endl;
    cout << "Names: " << stats.namesSkipped
         << "  No match: " << stats.noMatch << endl;
    cout << "\nWord frequency" << endl;
    for (int i = 0; i < freqSize; i++)
        cout << "  " << freq[i].word << " : " << freq[i].count << endl;
}

// Start the HTML report: page head and the document heading
void writeHtmlStart(ofstream &html, string textName) {
    html << "<!DOCTYPE html>\n<html>\n<head>\n<meta charset=\"UTF-8\">\n"
         << "<title>Spell-check report</title>\n<style>\n"
         << "body { font-family: Arial, sans-serif; max-width: 700px;"
         << " margin: 30px auto; padding: 0 16px; }\n"
         << ".doc { border: 1px solid #ccc; padding: 12px; line-height: 1.8; }\n"
         << ".wrong { text-decoration: underline wavy red; cursor: help; }\n"
         << "td, th { border: 1px solid #ccc; padding: 4px 10px; }\n"
         << "table { border-collapse: collapse; }\n"
         << "</style>\n</head>\n<body>\n"
         << "<h2>Spell-check report: " << htmlEscape(textName) << "</h2>\n"
         << "<p>Unknown words are underlined. Hover over one to see"
         << " suggestions.</p>\n<div class=\"doc\">\n";
}

// Finish the HTML report: statistics and the frequency table
void writeHtmlEnd(ofstream &html, Stats stats,
                  const WordFreq freq[], int freqSize) {
    html << "</div>\n<h3>Statistics</h3>\n<p>Words: " << stats.words
         << " | Sentences: " << stats.sentences
         << " | Unknown: " << stats.unknown
         << " | Caps skipped: " << stats.capsSkipped
         << " | Names skipped: " << stats.namesSkipped
         << " | No close match: " << stats.noMatch << "</p>\n"
         << "<h3>Word frequency</h3>\n<table>\n"
         << "<tr><th>Word</th><th>Count</th></tr>\n";
    for (int i = 0; i < freqSize; i++)
        html << "<tr><td>" << htmlEscape(freq[i].word) << "</td><td>"
             << freq[i].count << "</td></tr>\n";
    html << "</table>\n</body>\n</html>\n";
}

// static: these arrays are too big for the normal stack
static string dict[MAX_WORDS];
static WordFreq freq[MAX_FREQ];

// Check one document: print results and save report.html
bool checkDocument(string textName, int dictSize) {
    int freqSize = 0;
    Stats stats = {0, 0, 0, 0, 0, 0};

    ofstream html("report.html");
    if (!html) {
        cout << "Error: cannot create report.html" << endl;
        return false;
    }
    writeHtmlStart(html, textName);
    if (!processText(textName, dict, dictSize, freq, freqSize, stats, html))
        return false;
    printReport(stats, freq, freqSize);
    writeHtmlEnd(html, stats, freq, freqSize);
    html.close();
    cout << "\nReport saved to report.html" << endl;
    return true;
}

// Ask until the user types 1, 2 or 3
int readChoice() {
    string input;
    while (true) {
        cout << "\n1. Load dictionary\n2. Check a document\n3. Exit\n"
             << "Choice: ";
        if (!getline(cin, input)) return 3;     // input closed: exit
        if (input == "1" || input == "2" || input == "3")
            return input[0] - '0';
        cout << "Please type 1, 2 or 3." << endl;
    }
}

int main(int argc, char *argv[]) {
    int dictSize = 0;

    // Quick mode: spellcheck dictionary.txt document.txt
    if (argc >= 3) {
        if (!loadDictionary(argv[1], dict, dictSize))
            return 1;
        if (!checkDocument(argv[2], dictSize))
            return 1;
        return 0;
    }

    // Menu mode
    int choice = readChoice();
    while (choice != 3) {
        string name;
        if (choice == 1) {
            cout << "Dictionary file: ";
            getline(cin, name);
            if (loadDictionary(name, dict, dictSize))
                cout << "Loaded " << dictSize << " words." << endl;
            else
                dictSize = 0;
        } else if (dictSize == 0) {
            cout << "Load a dictionary first (option 1)." << endl;
        } else {
            cout << "Document file: ";
            getline(cin, name);
            checkDocument(name, dictSize);
        }
        choice = readChoice();
    }
    return 0;
}
