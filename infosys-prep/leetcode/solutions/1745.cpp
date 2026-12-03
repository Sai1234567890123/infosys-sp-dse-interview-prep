// LC 1745 Palindrome Partitioning IV
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool checkPartitioning(string s) {
        int n = s.size();
        // pal[i][j] = s[i..j] is a palindrome
        vector<vector<char>> pal(n, vector<char>(n, 0));
        for (int i = n - 1; i >= 0; i--)
            for (int j = i; j < n; j++)
                pal[i][j] = (s[i] == s[j]) && (j - i < 2 || pal[i + 1][j - 1]);
        // try every pair of cut points: s[0..i], s[i+1..j], s[j+1..n-1]
        for (int i = 0; i < n - 2; i++) if (pal[0][i])
            for (int j = i + 1; j < n - 1; j++)
                if (pal[i + 1][j] && pal[j + 1][n - 1]) return true;
        return false;
    }
};
// ---- tests ----
bool isPal(const string& t) { return equal(t.begin(), t.end(), t.rbegin()); }
bool brute(const string& s) {
    int n = s.size();
    for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++)
        if (isPal(s.substr(0, i)) && isPal(s.substr(i, j - i)) && isPal(s.substr(j))) return true;
    return false;
}
int main() {
    bool ok = true;
    if (Solution().checkPartitioning("abcbdd") != true) { ok = false; cout << "FAIL 1745 ex1\n"; }
    if (Solution().checkPartitioning("bcbddxy") != false) { ok = false; cout << "FAIL 1745 ex2\n"; }
    mt19937 rng(2);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 8 + 3; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        if (Solution().checkPartitioning(s) != brute(s)) { ok = false; cout << "FAIL 1745 brute " << s << "\n"; break; }
    }
    if (ok) cout << "OK 1745\n";
}
