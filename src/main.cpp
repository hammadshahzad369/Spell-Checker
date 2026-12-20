// Mini Spell-Checker and Text Statistics
// Run:  spellcheck data/dictionary.txt data/sample.txt
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX_WORDS = 50000;   // dictionary size limit
const int MAX_FREQ  = 5000;    // different words we can count
const int MAX_SUGG  = 5;       // suggestions per word

struct WordFreq {
    string word;
    int count;
};

struct Stats {
    int words;
    int sentences;
    int unknown;
    int capsSkipped;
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

// Helper: keep the candidate if it is a real word and new
void tryCandidate(string cand, const string dict[], int size,
                  string sugg[], int &count) {
    if (count >= MAX_SUGG) return;
    if (binarySearch(dict, size, cand) == -1) return;
    for (int i = 0; i < count; i++)
        if (sugg[i] == cand) return;    // already in the list
    sugg[count] = cand;
    count++;
}

// Try all changes that are one edit away
int findSuggestions(string word, const string dict[], int size, string sugg[]) {
    int count = 0;
    int len = word.length();

    // 1. Delete one letter
    for (int i = 0; i < len; i++)
        tryCandidate(word.substr(0, i) + word.substr(i + 1),
                     dict, size, sugg, count);

    // 2. Swap two neighbours
    for (int i = 0; i + 1 < len; i++) {
        string cand = word;
        char temp = cand[i];
        cand[i] = cand[i + 1];
        cand[i + 1] = temp;
        tryCandidate(cand, dict, size, sugg, count);
    }

    // 3. Replace one letter
    for (int i = 0; i < len; i++) {
        for (char c = 'a'; c <= 'z'; c++) {
            if (c == word[i]) continue;
            string cand = word;
            cand[i] = c;
            tryCandidate(cand, dict, size, sugg, count);
        }
    }

    // 4. Insert one letter
    for (int i = 0; i <= len; i++)
        for (char c = 'a'; c <= 'z'; c++)
            tryCandidate(word.substr(0, i) + c + word.substr(i),
                         dict, size, sugg, count);

    return count;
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

// Clean one word, then check it
void checkWord(string token, const string dict[], int dictSize,
               WordFreq freq[], int &freqSize, Stats &stats) {
    string word = cleanWord(token);
    if (word == "") return;

    stats.words++;
    string lower = toLower(word);
    addToFrequency(freq, freqSize, lower);

    if (isNumber(word)) return;          // counted, not checked
    if (isAllCaps(word)) {               // twist T2
        stats.capsSkipped++;
        cout << word << " skipped (caps)" << endl;
        return;
    }
    if (binarySearch(dict, dictSize, lower) != -1) return;   // correct

    stats.unknown++;
    string sugg[MAX_SUGG];
    int count = findSuggestions(lower, dict, dictSize, sugg);
    cout << word << " -> ";
    if (count == 0) cout << "no suggestion found";
    for (int i = 0; i < count; i++) {
        if (i > 0) cout << ", ";
        cout << sugg[i];
    }
    cout << endl;
}

// Read the document line by line and split it into words
bool processText(string fileName, const string dict[], int dictSize,
                 WordFreq freq[], int &freqSize, Stats &stats) {
    ifstream file(fileName.c_str());
    if (!file) {
        cout << "Error: cannot open " << fileName << endl;
        return false;
    }
    string line;
    while (getline(file, line)) {
        stats.sentences += countSentences(line);
        string token = "";
        for (int i = 0; i <= (int)line.length(); i++) {
            // a space, a hyphen or the end of the line ends a word
            if (i == (int)line.length() || isSpaceChar(line[i])
                || line[i] == '-') {
                checkWord(token, dict, dictSize, freq, freqSize, stats);
                token = "";
            } else {
                token += line[i];
            }
        }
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
    cout << "\nWord frequency" << endl;
    for (int i = 0; i < freqSize; i++)
        cout << "  " << freq[i].word << " : " << freq[i].count << endl;
}

// static: these arrays are too big for the normal stack
static string dict[MAX_WORDS];
static WordFreq freq[MAX_FREQ];

int main(int argc, char *argv[]) {
    string dictName, textName;
    if (argc >= 3) {
        dictName = argv[1];
        textName = argv[2];
    } else {
        cout << "Dictionary file: ";
        cin >> dictName;
        cout << "Document file: ";
        cin >> textName;
    }

    int dictSize = 0;
    int freqSize = 0;
    Stats stats = {0, 0, 0, 0};

    if (!loadDictionary(dictName, dict, dictSize))
        return 1;

    if (!processText(textName, dict, dictSize, freq, freqSize, stats))
        return 1;
    printReport(stats, freq, freqSize);
    return 0;
}
