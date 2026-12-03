// LC 1092 Shortest Common Supersequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string shortestCommonSupersequence(string str1, string str2) {
        int n = str1.size(), m = str2.size();
        // L[i][j] = LCS length of str1[i..] and str2[j..]
        vector<vector<int>> L(n + 1, vector<int>(m + 1, 0));
        for (int i = n - 1; i >= 0; i--)
            for (int j = m - 1; j >= 0; j--)
                L[i][j] = str1[i] == str2[j] ? L[i + 1][j + 1] + 1 : max(L[i + 1][j], L[i][j + 1]);
        // walk the table: shared LCS chars are written once, everything else is copied as is
        string res; int i = 0, j = 0;
        while (i < n && j < m) {
            if (str1[i] == str2[j]) { res += str1[i]; i++; j++; }
            else if (L[i + 1][j] >= L[i][j + 1]) res += str1[i++];   // skipping str1[i] keeps the LCS
            else res += str2[j++];
        }
        res += str1.substr(i) + str2.substr(j);   // leftovers of whichever string is not finished
        return res;
    }
};
// ---- tests ----
bool isSub(const string& s, const string& t) { size_t k = 0; for (char c : t) if (k < s.size() && s[k] == c) k++; return k == s.size(); }
int bfsLen(const string& a, const string& b) {   // shortest supersequence length by BFS over (i,j)
    int n = a.size(), m = b.size(); vector<vector<int>> d(n + 1, vector<int>(m + 1, -1));
    queue<pair<int,int>> q; q.push({0, 0}); d[0][0] = 0;
    while (!q.empty()) {
        auto [i, j] = q.front(); q.pop();
        for (char c = 'a'; c <= 'c'; c++) {
            int ni = i + (i < n && a[i] == c), nj = j + (j < m && b[j] == c);
            if (d[ni][nj] == -1) { d[ni][nj] = d[i][j] + 1; q.push({ni, nj}); }
        }
    }
    return d[n][m];
}
bool check(const string& a, const string& b, const string& r, int len) { return isSub(a, r) && isSub(b, r) && (int)r.size() == len; }
int main() {
    bool ok = true;
    ok &= check("abac", "cab", Solution().shortestCommonSupersequence("abac", "cab"), 5);
    ok &= Solution().shortestCommonSupersequence("aaaaaaaa", "aaaaaaaa") == "aaaaaaaa";
    if (!ok) { cout << "FAIL 1092 examples\n"; return 0; }
    mt19937 rng(31);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 8, m = 1 + rng() % 8; string a(n, 'a'), b(m, 'a');
        for (auto& c : a) c = 'a' + rng() % 3;
        for (auto& c : b) c = 'a' + rng() % 3;
        if (!check(a, b, Solution().shortestCommonSupersequence(a, b), bfsLen(a, b))) { ok = false; break; }
    }
    cout << (ok ? "OK 1092" : "FAIL 1092 brute") << "\n";
}
