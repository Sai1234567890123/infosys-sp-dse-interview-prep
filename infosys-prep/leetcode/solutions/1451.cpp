// LC 1451 Rearrange Words in a Sentence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string arrangeWords(string text) {
        text[0] = tolower(text[0]);                    // first word may move, so lowercase it
        stringstream ss(text);
        vector<string> words; string w;
        while (ss >> w) words.push_back(w);
        // stable sort keeps the original order among equal lengths
        stable_sort(words.begin(), words.end(),
                    [](const string &a, const string &b) { return a.size() < b.size(); });
        string res;
        for (auto &x : words) { if (!res.empty()) res += ' '; res += x; }
        res[0] = toupper(res[0]);                      // capitalise the new first word
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().arrangeWords("Leetcode is cool") == "Is cool leetcode";
    ok &= Solution().arrangeWords("Keep calm and code on") == "On and keep calm code";
    ok &= Solution().arrangeWords("To be or not to be") == "To be or to be not";
    cout << (ok ? "OK 1451" : "FAIL 1451") << endl;
}
