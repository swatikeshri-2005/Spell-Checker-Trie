#include <bits/stdc++.h>
using namespace std;

/* ===================== TRIE NODE ===================== */
struct TrieNode {
    TrieNode* children[26];
    bool isEndOfWord;

    TrieNode() {
        isEndOfWord = false;
        for (int i = 0; i < 26; i++)
            children[i] = nullptr;
    }
};

/* ===================== TRIE CLASS ===================== */
class Trie {
private:
    TrieNode* root;

    void suggestionDFS(TrieNode* node, string currentWord,
                       vector<string>& suggestions) {
        if (node->isEndOfWord)
            suggestions.push_back(currentWord);

        for (char ch = 'a'; ch <= 'z'; ch++) {
            int index = ch - 'a';
            if (node->children[index]) {
                suggestionDFS(node->children[index],
                              currentWord + ch, suggestions);
            }
        }
    }

public:
    Trie() {
        root = new TrieNode();
    }

    void insert(const string& word) {
        TrieNode* current = root;
        for (char ch : word) {
            if (!isalpha(ch)) continue;
            ch = tolower(ch);

            int index = ch - 'a';
            if (!current->children[index])
                current->children[index] = new TrieNode();

            current = current->children[index];
        }
        current->isEndOfWord = true;
    }

    bool search(const string& word) {
        TrieNode* current = root;
        for (char ch : word) {
            if (!isalpha(ch)) return false;
            ch = tolower(ch);

            int index = ch - 'a';
            if (!current->children[index])
                return false;

            current = current->children[index];
        }
        return current->isEndOfWord;
    }

    vector<string> getSuggestions(const string& prefix) {
        TrieNode* current = root;
        vector<string> suggestions;

        for (char ch : prefix) {
            if (!isalpha(ch)) return suggestions;
            ch = tolower(ch);

            int index = ch - 'a';
            if (!current->children[index])
                return suggestions;

            current = current->children[index];
        }

        suggestionDFS(current, prefix, suggestions);
        return suggestions;
    }
};

/* ===================== MAIN FUNCTION ===================== */
int main() {
    Trie spellChecker;
    ifstream file("../data/dictionary.txt");

    if (!file.is_open()) {
        cout << "Error: Dictionary file not found!\n";
        return 0;
    }

    string word;
    while (file >> word) {
        spellChecker.insert(word);
    }
    file.close();

    cout << "===== SPELL CHECKER USING TRIE =====\n";
    cout << "Type 'exit' to quit\n\n";

    while (true) {
        cout << "Enter a word: ";
        cin >> word;

        if (word == "exit")
            break;

        if (spellChecker.search(word)) {
            cout << "✔ Correct spelling\n\n";
        } else {
            cout << "❌ Incorrect spelling\n";
            cout << "Suggestions:\n";

            string prefix = word.substr(0, min(2, (int)word.length()));
            vector<string> suggestions = spellChecker.getSuggestions(prefix);

            if (suggestions.empty()) {
                cout << "No suggestions found\n";
            } else {
                for (auto& s : suggestions)
                    cout << "- " << s << endl;
            }
            cout << endl;
        }
    }

    return 0;
}
