// LC 524 Longest Word in Dictionary through Deleting
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    // true if w can be obtained from s by deleting characters
    bool isSubseq(const string &w, const string &s) {
        size_t i = 0;
        for (char c : s) if (i < w.size() && w[i] == c) i++;
        return i == w.size();
    }
    string findLongestWord(string s, vector<string>& dictionary) {
        string best = "";
        for (auto &w : dictionary) {
            // only check words that would beat the current best
            if (w.size() > best.size() || (w.size() == best.size() && w < best))
                if (isSubseq(w, s)) best = w;
        }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<string> d{"ale","apple","monkey","plea"}; ok &= Solution().findLongestWord("abpcplea", d) == "apple"; }
    { vector<string> d{"a","b","c"}; ok &= Solution().findLongestWord("abpcplea", d) == "a"; }
    cout << (ok ? "OK 524" : "FAIL 524") << endl;
}
