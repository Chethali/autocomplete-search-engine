#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    unordered_map<char, TrieNode*> children;
    bool isEndOfWord;
    int frequency;

    TrieNode() {
        isEndOfWord = false;
        frequency = 0;
    }
};

class Trie {
private:
    TrieNode* root;

    void dfs(TrieNode* node, string prefix, vector<pair<string,int>>& results) {
        if(node->isEndOfWord)
            results.push_back({prefix, node->frequency});
        for(auto it : node->children)
            dfs(it.second, prefix + it.first, results);
    }

public:
    Trie() {
        root = new TrieNode();
    }

    void insert(const string &word) {
        TrieNode* curr = root;
        for(char c : word) {
            if(!curr->children.count(c))
                curr->children[c] = new TrieNode();
            curr = curr->children[c];
        }
        curr->isEndOfWord = true;
        curr->frequency += 1;
    }

    vector<string> getSuggestions(const string &prefix, int k=5) {
        TrieNode* curr = root;
        vector<string> suggestions;
        for(char c : prefix) {
            if(!curr->children.count(c))
                return suggestions;
            curr = curr->children[c];
        }

        vector<pair<string,int>> results;
        dfs(curr, prefix, results);

        sort(results.begin(), results.end(), [](auto &a, auto &b) {
            if(a.second != b.second) return a.second > b.second;
            return a.first < b.first;
        });

        for(int i=0; i<min(k,(int)results.size()); i++)
            suggestions.push_back(results[i].first);

        return suggestions;
    }

    // Update frequency for search history
    void updateHistory(const string &word) {
        TrieNode* curr = root;
        for(char c : word) {
            if(!curr->children.count(c))
                curr->children[c] = new TrieNode();
            curr = curr->children[c];
        }
        curr->isEndOfWord = true;
        curr->frequency += 1; // increase because user searched this word
    }
};

int main() {
    Trie trie;

    // Load dictionary from file
    ifstream infile("dictionary.txt");
    string word;
    while(infile >> word) {
        transform(word.begin(), word.end(), word.begin(), ::tolower);
        trie.insert(word);
    }
    infile.close();

    string prefix;
    while(true) {
        cout << "\nEnter a prefix (or 'exit' to quit): ";
        cin >> prefix;
        if(prefix == "exit") break;
        transform(prefix.begin(), prefix.end(), prefix.begin(), ::tolower);

        vector<string> results = trie.getSuggestions(prefix, 5);

        if(results.empty()) {
            cout << "No suggestions found for \"" << prefix << "\"" << endl;
        } else {
            cout << "Top suggestions:\n";
            for(string s : results)
                cout << s << endl;
        }

        // Let’s assume user picks the first suggestion (real apps track clicks)
        if(!results.empty())
            trie.updateHistory(results[0]);
    }

    return 0;
}