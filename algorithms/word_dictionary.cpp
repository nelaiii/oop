#include <iostream>
#include <string>
using namespace std;

class TrieNode {
public:
    TrieNode* children[26];
    bool isEnd;
    TrieNode() : isEnd(false) {
        for (int i = 0; i < 26; i++) children[i] = nullptr;
    }
    ~TrieNode() {
        for (int i = 0; i < 26; i++) delete children[i];
    }
};

class WordDictionary {
    TrieNode* root;

    bool searchFrom(TrieNode* node, const string& word, int position) const {
        if (position == (int)word.size()) return node->isEnd;

        char symbol = word[position];
        if (symbol == '.') {
            for (int i = 0; i < 26; i++) {
                if (node->children[i] != nullptr &&
                    searchFrom(node->children[i], word, position + 1)) return true;
            }
            return false;
        }

        int index = symbol - 'a';
        if (index < 0 || index >= 26 || node->children[index] == nullptr) return false;
        return searchFrom(node->children[index], word, position + 1);
    }

public:
    WordDictionary() { root = new TrieNode(); }
    ~WordDictionary() { delete root; }

    void addWord(const string& word) {
        TrieNode* current = root;
        for (char symbol : word) {
            int index = symbol - 'a';
            if (index < 0 || index >= 26) return;
            if (current->children[index] == nullptr)
                current->children[index] = new TrieNode();
            current = current->children[index];
        }
        current->isEnd = true;
    }

    bool search(const string& word) const {
        return searchFrom(root, word, 0);
    }
};

int main() {
    WordDictionary dictionary;
    dictionary.addWord("bad");
    dictionary.addWord("dad");
    dictionary.addWord("mad");

    cout << boolalpha;
    cout << "Поиск bad: " << dictionary.search("bad") << endl;
    cout << "Поиск .ad: " << dictionary.search(".ad") << endl;
    cout << "Поиск b..: " << dictionary.search("b..") << endl;
    cout << "Поиск pad: " << dictionary.search("pad") << endl;
    return 0;
}
