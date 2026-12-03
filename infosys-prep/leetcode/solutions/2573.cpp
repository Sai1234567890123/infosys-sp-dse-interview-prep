// LC 2573 Find the String with LCP
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string findTheString(vector<vector<int>>& lcp) {
        int n = lcp.size();
        string word(n, 0);
        char next = 'a';
        // greedy: the first unassigned position gets the smallest unused letter,
        // and every later j with lcp[i][j] > 0 must share that letter
        for (int i = 0; i < n; i++) {
            if (word[i]) continue;
            if (next > 'z') return "";                   // needs more than 26 letters
            for (int j = i; j < n; j++)
                if (lcp[i][j] > 0) word[j] = next;
            next++;
        }
        for (int i = 0; i < n; i++) if (!word[i]) return "";
        // verify: recompute the real lcp of word from the bottom-right corner
        for (int i = n - 1; i >= 0; i--)
            for (int j = n - 1; j >= 0; j--) {
                int expect = 0;
                if (word[i] == word[j]) expect = 1 + ((i + 1 < n && j + 1 < n) ? lcp[i + 1][j + 1] : 0);
                if (lcp[i][j] != expect) return "";
            }
        return word;
    }
};
// ---- tests ----
vector<vector<int>> lcpOf(const string& w) {
    int n = w.size(); vector<vector<int>> l(n + 1, vector<int>(n + 1, 0));
    for (int i = n - 1; i >= 0; i--) for (int j = n - 1; j >= 0; j--) l[i][j] = w[i] == w[j] ? l[i + 1][j + 1] + 1 : 0;
    vector<vector<int>> r(n, vector<int>(n)); for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) r[i][j] = l[i][j];
    return r;
}
string brute(vector<vector<int>>& lcp) {   // all strings over a..e in lexicographic order
    int n = lcp.size(), tot = 1; for (int i = 0; i < n; i++) tot *= 5;
    for (int c = 0; c < tot; c++) {
        string w(n, 'a'); int x = c; for (int i = n - 1; i >= 0; i--) { w[i] = 'a' + x % 5; x /= 5; }
        if (lcpOf(w) == lcp) return w;
    }
    return "";
}
int main() {
    bool ok = true;
    vector<vector<vector<int>>> in = {{{4,0,2,0},{0,3,0,1},{2,0,2,0},{0,1,0,1}},{{4,3,2,1},{3,3,2,1},{2,2,2,1},{1,1,1,1}},{{4,3,2,1},{3,3,2,1},{2,2,2,1},{1,1,1,3}}};
    vector<string> out = {"abab","aaaa",""};
    for (int i = 0; i < 3; i++) if (Solution().findTheString(in[i]) != out[i]) { ok = false; cout << "FAIL 2573 ex" << i + 1 << "\n"; }
    mt19937 rng(2573);
    for (int it = 0; it < 400 && ok; it++) {
        int n = rng() % 5 + 1; string w; for (int i = 0; i < n; i++) w += char('a' + rng() % 3);
        auto l = lcpOf(w);
        if (rng() % 2) { int i = rng() % n, j = rng() % n; l[i][j] = rng() % (n + 1); }   // maybe break it
        if (Solution().findTheString(l) != brute(l)) { ok = false; cout << "FAIL 2573 brute\n"; }
    }
    // 27 distinct letters needed -> impossible
    vector<vector<int>> big(27, vector<int>(27, 0)); for (int i = 0; i < 27; i++) big[i][i] = 1;
    if (Solution().findTheString(big) != "") { ok = false; cout << "FAIL 2573 27\n"; }
    if (ok) cout << "OK 2573\n";
}
