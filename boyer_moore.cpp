#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// Brute Force String Matching
void bruteForce(string text, string pattern) {
    int n = text.length();
    int m = pattern.length();
    int comparisons = 0;
    vector<int> positions;

    for (int i = 0; i <= n - m; i++) {
        int j = 0;

        while (j < m) {
            comparisons++;

            if (text[i + j] != pattern[j])
                break;

            j++;
        }

        if (j == m)
            positions.push_back(i);
    }

    cout << "\nBrute Force String Matching:\n";

    if (positions.empty()) {
        cout << "Pattern not found.\n";
    } else {
        cout << "Pattern found at index: ";
        for (int pos : positions)
            cout << pos << " ";
        cout << "\n";
    }

    cout << "Character comparisons: " << comparisons << "\n";
}

// Boyer-Moore Bad Character Heuristic
void boyerMoore(string text, string pattern) {
    int n = text.length();
    int m = pattern.length();
    int comparisons = 0;

    vector<int> positions;
    vector<int> last(256, -1);

    // Build the last occurrence table
    for (int i = 0; i < m; i++)
        last[(unsigned char)pattern[i]] = i;

    int shift = 0;

    while (shift <= n - m) {
        int j = m - 1;

        // Compare pattern from right to left
        while (j >= 0) {
            comparisons++;

            if (pattern[j] != text[shift + j])
                break;

            j--;
        }

        if (j < 0) {
            positions.push_back(shift);

            if (shift + m < n) {
                shift += m - last[(unsigned char)text[shift + m]];
            } else {
                shift++;
            }
        } else {
            int badCharShift =
                j - last[(unsigned char)text[shift + j]];

            shift += max(1, badCharShift);
        }
    }

    cout << "\nBoyer-Moore String Matching:\n";

    if (positions.empty()) {
        cout << "Pattern not found.\n";
    } else {
        cout << "Pattern found at index: ";
        for (int pos : positions)
            cout << pos << " ";
        cout << "\n";
    }

    cout << "Character comparisons: " << comparisons << "\n";
}

int main() {
    string text, pattern;

    cout << "Enter the text: ";
    getline(cin, text);

    cout << "Enter the pattern: ";
    getline(cin, pattern);

    if (pattern.empty()) {
        cout << "Pattern cannot be empty.\n";
        return 0;
    }

    if (pattern.length() > text.length()) {
        cout << "\nPattern is longer than the text.\n";
        return 0;
    }

    bruteForce(text, pattern);
    boyerMoore(text, pattern);

    return 0;
}