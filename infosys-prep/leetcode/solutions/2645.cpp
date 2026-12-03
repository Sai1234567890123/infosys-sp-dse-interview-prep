// LC 2645 Minimum Additions to Make Valid String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int addMinimum(string word) {
        int groups = 1;                          // number of "abc" blocks needed
        for (int i = 1; i < (int)word.size(); i++)
            if (word[i] <= word[i - 1]) groups++; // cannot continue the current block -> start a new one
        return 3 * groups - (int)word.size();     // every block has 3 letters, the rest are insertions
    }
};
// ---- tests ----
int brute(const string& w) {
    // smallest k such that w is a subsequence of "abc" repeated k times
    for (int k = 1; ; k++) {
        string t; for (int i = 0; i < k; i++) t += "abc";
        size_t j = 0; for (char c : t) if (j < w.size() && w[j] == c) j++;
        if (j == w.size()) return 3 * k - (int)w.size();
    }
}
int main() {
    bool ok = true;
    auto chk = [&](string s, int exp) {
        int got = Solution().addMinimum(s);
        if (got != exp) { ok = false; cout << "FAIL 2645 " << s << " got " << got << " exp " << exp << "\n"; }
    };
    chk("b", 2); chk("aaa", 6); chk("abc", 0);
    mt19937 rng(59);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 12; string s;
        for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        chk(s, brute(s));
    }
    cout << (ok ? "OK 2645" : "FAIL 2645") << "\n";
}
