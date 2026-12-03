// LC 2825 Make String a Subsequence Using Cyclic Increments
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canMakeSubsequence(string str1, string str2) {
        int j = 0, m = str2.size();
        for (char c : str1) {
            if (j == m) break;
            char next = (c == 'z') ? 'a' : c + 1;     // the char after one cyclic increment
            if (c == str2[j] || next == str2[j]) j++; // greedily match as early as possible
        }
        return j == m;
    }
};
// ---- tests ----
bool isSub(const string& a, const string& b) { int j = 0; for (char c : a) if (j < (int)b.size() && c == b[j]) j++; return j == (int)b.size(); }
bool brute(string a, string b) {
    int n = a.size();
    for (int mask = 0; mask < (1 << n); mask++) {
        string t = a;
        for (int i = 0; i < n; i++) if (mask >> i & 1) t[i] = t[i] == 'z' ? 'a' : t[i] + 1;
        if (isSub(t, b)) return true;
    }
    return false;
}
int main() {
    bool ok = true;
    ok &= Solution().canMakeSubsequence("abc", "ad") == true;
    ok &= Solution().canMakeSubsequence("zc", "ad") == true;
    ok &= Solution().canMakeSubsequence("ab", "d") == false;
    mt19937 rng(5);
    string al = "abcyz";
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8, m = 1 + rng() % 4; string a, b;
        for (int i = 0; i < n; i++) a += al[rng() % 5];
        for (int i = 0; i < m; i++) b += al[rng() % 5];
        if (Solution().canMakeSubsequence(a, b) != brute(a, b)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2825" : "FAIL 2825") << "\n";
}
