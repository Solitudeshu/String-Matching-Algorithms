#include <iostream>
#include <string>

#define MAX 100005

using namespace std;

// Build the prefix function (KMP array) for the pattern
void buildKMP(const string &pattern, int kmp[]) {
    int m = pattern.size() - 1;
    int k = kmp[1] = 0;

    for (int i = 2; i <= m; i++) {
        while (k > 0 && pattern[i] != pattern[k + 1]) k = kmp[k];
        if (pattern[i] == pattern[k + 1]) kmp[i] = ++k;
        else kmp[i] = 0;
    }
}

// Search for the pattern in the text
void searchKMP(const string &pattern, const string &text, int kmp[], int match[]) {
    int m = pattern.size() - 1;
    int n = text.size() - 1;
    int k = 0;

    for (int i = 1; i <= n; i++) {
        while (k > 0 && text[i] != pattern[k + 1]) k = kmp[k];
        if (text[i] == pattern[k + 1]) match[i] = ++k;
        else match[i] = 0;

        if (match[i] == m)
            cout << "Pattern appears from index " << i - m + 1 << " to " << i << endl;
    }
}

void process() {
    string pattern, text;

    // Read pattern and text from standard input
    cin >> pattern;
    cin >> text;

    // Pad strings with a space for 1-based indexing in KMP
    pattern = " " + pattern;
    text = " " + text;

    int kmp[MAX], match[MAX];

    buildKMP(pattern, kmp);
    searchKMP(pattern, text, kmp, match);
}

int main() {
    /*
     * USAGE INSTRUCTIONS (KMP ALGORITHM):
     * 1. First line: Enter the pattern string to search for.
     * 2. Second line: Enter the text string.
     * * OUTPUT FORMAT:
     * "Pattern appears from index <start_index> to <end_index>"
     * Note: Indices are 1-based.
     */
     
    process();
    return 0;
}