// LC 1987 Number of Unique Good Subsequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfUniqueGoodSubsequences(string binary) {
        const long long MOD = 1e9 + 7;
        long long end0 = 0, end1 = 0;   // distinct subsequences that start with '1' and end in 0 / in 1
        bool hasZero = false;           // the single "0" is counted separately
        for (char c : binary) {
            if (c == '1') end1 = (end0 + end1 + 1) % MOD;   // append '1' to every one, plus the new "1"
            else { end0 = (end0 + end1) % MOD; hasZero = true; } // append '0' to every one
        }
        return (end0 + end1 + (hasZero ? 1 : 0)) % MOD;
    }
};
// ---- tests ----
int brute(const string& s) { // list every subsequence in a set
    set<string> st; int n = s.size();
    for (int m = 1; m < (1 << n); m++) {
        string t; for (int i = 0; i < n; i++) if (m >> i & 1) t += s[i];
        if (t == "0" || t[0] == '1') st.insert(t);
    }
    return st.size();
}
int main() {
    bool ok = true;
    vector<string> in = {"001", "11", "101"}; vector<int> out = {2, 2, 5};
    for (int i = 0; i < 3; i++) if (Solution().numberOfUniqueGoodSubsequences(in[i]) != out[i]) { ok = false; cout << "FAIL 1987 ex" << i + 1 << "\n"; }
    mt19937 rng(2);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 12 + 1; string s(n, '0'); for (auto& c : s) c = '0' + rng() % 2;
        if (Solution().numberOfUniqueGoodSubsequences(s) != brute(s)) { ok = false; cout << "FAIL 1987 brute " << s << "\n"; }
    }
    if (ok) cout << "OK 1987\n";
}
