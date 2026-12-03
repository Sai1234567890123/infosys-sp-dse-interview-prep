// LC 3529 Count Cells in Overlapping Horizontal and Vertical Substrings
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // covered[i] = 1 if position i of text lies inside some occurrence of pat (KMP + difference array)
    vector<int> cover(const string& text, const string& pat) {
        int n = text.size(), k = pat.size();
        vector<int> fail(k, 0);                              // KMP failure function
        for (int i = 1, j = 0; i < k; i++) {
            while (j > 0 && pat[i] != pat[j]) j = fail[j-1];
            if (pat[i] == pat[j]) j++;
            fail[i] = j;
        }
        vector<int> diff(n + 1, 0);
        for (int i = 0, j = 0; i < n; i++) {
            while (j > 0 && text[i] != pat[j]) j = fail[j-1];
            if (text[i] == pat[j]) j++;
            if (j == k) { diff[i - k + 1]++; diff[i + 1]--; j = fail[j-1]; }   // occurrence [i-k+1, i]
        }
        vector<int> cov(n);
        for (int i = 0, run = 0; i < n; i++) { run += diff[i]; cov[i] = run > 0; }
        return cov;
    }
public:
    int countCells(vector<vector<char>>& grid, string pattern) {
        int m = grid.size(), n = grid[0].size();
        string h, v;                                          // row-major and column-major readings (wrapping)
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) h += grid[i][j];
        for (int j = 0; j < n; j++) for (int i = 0; i < m; i++) v += grid[i][j];
        vector<int> ch = cover(h, pattern), cv = cover(v, pattern);
        int cnt = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (ch[i * n + j] && cv[j * m + i]) cnt++;   // same cell in both readings
        return cnt;
    }
};
// ---- tests ----
int brute(vector<vector<char>>& g, const string& p) {
    int m = g.size(), n = g[0].size(), k = p.size(), N = m * n;
    vector<int> H(N, 0), V(N, 0);   // indexed by cell i*n+j
    for (int s = 0; s + k <= N; s++) {
        bool okh = true, okv = true;
        for (int t = 0; t < k; t++) { int a = s + t; if (g[a / n][a % n] != p[t]) okh = false; if (g[a % m][a / m] != p[t]) okv = false; }
        for (int t = 0; t < k; t++) { int a = s + t; if (okh) H[(a / n) * n + a % n] = 1; if (okv) V[(a % m) * n + a / m] = 1; }
    }
    int c = 0; for (int i = 0; i < N; i++) c += H[i] && V[i]; return c;
}
vector<vector<char>> mk(vector<string> v) { vector<vector<char>> b; for (auto &s : v) b.push_back(vector<char>(s.begin(), s.end())); return b; }
int main() {
    bool ok = true;
    { auto g = mk({"aacc","bbbc","aaba","caac","aaba"}); ok &= Solution().countCells(g, "abaca") == 1; }
    { auto g = mk({"caaa","aaba","bbaa","aaba"}); ok &= Solution().countCells(g, "aba") == 4; }
    { auto g = mk({"a"}); ok &= Solution().countCells(g, "a") == 1; }
    mt19937 rng(28);
    for (int it = 0; it < 500 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5; vector<vector<char>> g(m, vector<char>(n)); for (auto &r : g) for (auto &x : r) x = 'a' + rng() % 2;
        int k = 1 + rng() % min(4, m * n); string p; for (int i = 0; i < k; i++) p += char('a' + rng() % 2);
        if (Solution().countCells(g, p) != brute(g, p)) ok = false;
    }
    cout << (ok ? "OK 3529" : "FAIL 3529") << "\n";
}
