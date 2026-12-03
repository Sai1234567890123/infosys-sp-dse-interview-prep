// LC 1754 Largest Merge Of Two Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string largestMerge(string word1, string word2) {
        string merge;
        int i = 0, j = 0, n = word1.size(), m = word2.size();
        while (i < n || j < m) {
            // take from the word whose REMAINING SUFFIX is larger; this also breaks ties on equal first letters
            if (word1.compare(i, string::npos, word2, j, string::npos) > 0) merge += word1[i++];
            else merge += word2[j++];
        }
        return merge;
    }
};
// ---- tests ----
map<pair<string,string>, string> memo;
string brute(const string &a, const string &b) {
    if (a.empty()) return b;
    if (b.empty()) return a;
    auto key = make_pair(a, b);
    auto it = memo.find(key); if (it != memo.end()) return it->second;
    string r = max(a[0] + brute(a.substr(1), b), b[0] + brute(a, b.substr(1)));
    return memo[key] = r;
}
int main() {
    bool ok = true;
    ok &= Solution().largestMerge("cabaa", "bcaaa") == "cbcabaaaaa";
    ok &= Solution().largestMerge("abcabc", "abdcaba") == "abdcabcabcaba";
    mt19937 rng(1754);
    for (int it = 0; it < 500 && ok; it++) {
        auto rs = [&]() { int L = 1 + rng() % 6; string s; for (int i = 0; i < L; i++) s += char('a' + rng() % 3); return s; };
        string a = rs(), b = rs();
        memo.clear();
        if (Solution().largestMerge(a, b) != brute(a, b)) { ok = false; cout << "FAIL 1754 brute " << a << " " << b << "\n"; }
    }
    cout << (ok ? "OK 1754" : "FAIL 1754") << "\n";
}
