// LC 1525 Number of Good Ways to Split a String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numSplits(string s) {
        int n = s.size();
        vector<int> suf(n + 1, 0);                   // suf[i] = distinct letters in s[i..n-1]
        bool seen[26] = {};
        for (int i = n - 1; i >= 0; i--) {
            suf[i] = suf[i + 1] + (seen[s[i] - 'a'] ? 0 : 1);
            seen[s[i] - 'a'] = true;
        }
        bool left[26] = {};
        int distinctLeft = 0, good = 0;
        for (int i = 0; i + 1 < n; i++) {            // split after position i
            if (!left[s[i] - 'a']) { left[s[i] - 'a'] = true; distinctLeft++; }
            if (distinctLeft == suf[i + 1]) good++;
        }
        return good;
    }
};
// ---- tests ----
int brute(const string& s) {
    int c = 0;
    for (size_t i = 1; i < s.size(); i++) {
        set<char> a(s.begin(), s.begin() + i), b(s.begin() + i, s.end());
        if (a.size() == b.size()) c++;
    }
    return c;
}
int main() {
    bool ok = true;
    ok &= Solution().numSplits("aacaba") == 2;
    ok &= Solution().numSplits("abcd") == 1;
    mt19937 rng(3);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; string s(n, 'a'); for (auto &c : s) c = 'a' + rng() % 4;
        if (Solution().numSplits(s) != brute(s)) { ok = false; cout << "mismatch " << s << "\n"; }
    }
    cout << (ok ? "OK 1525" : "FAIL 1525") << "\n";
}
