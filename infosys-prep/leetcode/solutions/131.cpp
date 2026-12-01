// LC 131 Palindrome Partitioning
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<vector<string>> res;
    vector<string> cur;
    vector<vector<bool>> pal;                     // pal[i][j]: s[i..j] is a palindrome
    void dfs(const string& s, int start) {
        if (start == (int)s.size()) { res.push_back(cur); return; }
        for (int end = start; end < (int)s.size(); end++)
            if (pal[start][end]) {                // choose the next piece, recurse, undo
                cur.push_back(s.substr(start, end - start + 1));
                dfs(s, end + 1);
                cur.pop_back();
            }
    }
public:
    vector<vector<string>> partition(string s) {
        int n = s.size();
        pal.assign(n, vector<bool>(n, false));
        for (int i = n - 1; i >= 0; i--)
            for (int j = i; j < n; j++)
                pal[i][j] = s[i] == s[j] && (j - i < 2 || pal[i + 1][j - 1]);
        dfs(s, 0);
        return res;
    }
};
// ---- tests ----
vector<vector<string>> brute(const string& s) { // every cut mask
    int n = s.size(); vector<vector<string>> r;
    for (int m = 0; m < (1 << (n - 1)); m++) { vector<string> parts; string c; bool good = true;
        for (int i = 0; i < n; i++) { c += s[i]; if (i == n - 1 || (m >> i & 1)) { if (c != string(c.rbegin(), c.rend())) good = false; parts.push_back(c); c.clear(); } }
        if (good) r.push_back(parts); }
    return r;
}
bool same(vector<vector<string>> a, vector<vector<string>> b) { sort(a.begin(), a.end()); sort(b.begin(), b.end()); return a == b; }
int main() {
    bool ok = true;
    if (!same(Solution().partition("aab"), {{"a","a","b"},{"aa","b"}})) { ok = false; cout << "FAIL 131 ex1\n"; }
    if (!same(Solution().partition("a"), {{"a"}})) { ok = false; cout << "FAIL 131 ex2\n"; }
    mt19937 rng(20);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 1; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        if (!same(Solution().partition(s), brute(s))) { ok = false; cout << "FAIL 131 brute\n"; }
    }
    if (ok) cout << "OK 131\n";
}
