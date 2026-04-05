#include <iostream>
#include <vector>
#include <queue>
#include <string>

#define MAX 100005

using namespace std;

const int ALPHABET_SIZE = 128;

// Trie Node structure
struct Node {
    Node *child[ALPHABET_SIZE];
    Node *fail;
    Node *next[ALPHABET_SIZE];
    vector<int> found;
    
    Node() {
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            child[i] = next[i] = nullptr;
        }
        fail = nullptr;
    }
};

// Static array allocation for nodes (Competitive Programming style)
Node nodes[MAX];
int nodeCount = 0;

Node *createNode() {
    return &nodes[nodeCount++];
}

Node *root;
int numWord;
string words[MAX], text;

// Add a pattern to the Trie
void addString(const string &s, int id) {
    Node *p = root;
    for (char c : s) {
        if (p->child[(unsigned char)c] == nullptr)
            p->child[(unsigned char)c] = createNode();
        p = p->child[(unsigned char)c];
    }
    p->found.push_back(id);
}

// Build the Aho-Corasick automaton (Compute failure links)
void ahoCorasick() {
    root->fail = root;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        root->next[i] = root->child[i] != nullptr ? root->child[i] : root;
    }

    queue<Node *> que;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (root->child[i] != nullptr) {
            root->child[i]->fail = root;
            for (int j = 0; j < ALPHABET_SIZE; j++) {
                root->child[i]->next[j] = root->child[i]->child[j] != nullptr ? 
                                          root->child[i]->child[j] : root->next[j];
            }
            que.push(root->child[i]);
        }
    }

    while (!que.empty()) {
        Node *u = que.front();
        que.pop();
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            if (u->child[i] != nullptr) {
                Node *v = u->child[i];
                v->fail = u->fail->next[i];
                
                // Merge found results from the failure link
                for (int id : v->fail->found) {
                    v->found.push_back(id);
                }
                
                for (int j = 0; j < ALPHABET_SIZE; j++) {
                    v->next[j] = v->child[j] != nullptr ? v->child[j] : v->fail->next[j];
                }
                que.push(v);
            }
        }
    }
}

// Search for multiple dictionary words in the text
void search(const string &t) {
    Node *p = root;
    for (int i = 0; i < t.size(); i++) {
        p = p->next[(unsigned char)t[i]];
        for (int id : p->found) {
            int start_index = i - words[id].size() + 1;
            int end_index = i;
            cout << "Word [" << words[id] << "] appears from index " 
                 << start_index << " to " << end_index << endl;
        }
    }
}

int main() {
    /*
     * USAGE INSTRUCTIONS (AHO-CORASICK ALGORITHM):
     * 1. Enter the number of dictionary words.
     * 2. Enter each word in the dictionary.
     * 3. Enter the text string to search against.
     * * OUTPUT FORMAT:
     * "Word [pattern] appears from index <start_index> to <end_index>"
     * Note: Indices are 0-based.
     */
     
    root = createNode();
    
    if (cin >> numWord) {
        for (int i = 1; i <= numWord; i++) {
            cin >> words[i];
            addString(words[i], i);
        }
        
        ahoCorasick();
        
        cin >> text;
        search(text);
    }
    
    return 0;
}