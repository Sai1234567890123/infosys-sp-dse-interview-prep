// LC 2213 Longest Substring of One Repeating Character
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // per node: longest run starting at its left end, ending at its right end, and anywhere inside
    vector<int> pre, suf, best;
    string s;
    void pull(int node, int l, int r) {
        int m = (l + r) / 2, L = 2 * node, R = 2 * node + 1;
        int lenL = m - l + 1, lenR = r - m;
        bool join = s[m] == s[m + 1];                 // can runs cross the middle?
        pre[node] = (pre[L] == lenL && join) ? lenL + pre[R] : pre[L];
        suf[node] = (suf[R] == lenR && join) ? lenR + suf[L] : suf[R];
        best[node] = max(best[L], best[R]);
        if (join) best[node] = max(best[node], suf[L] + pre[R]);
    }
    void build(int node, int l, int r) {
        if (l == r) { pre[node] = suf[node] = best[node] = 1; return; }
        int m = (l + r) / 2;
        build(2 * node, l, m); build(2 * node + 1, m + 1, r);
        pull(node, l, r);
    }
    void update(int node, int l, int r, int pos) {
        if (l == r) return;   // a single char is always a run of length 1
        int m = (l + r) / 2;
        if (pos <= m) update(2 * node, l, m, pos); else update(2 * node + 1, m + 1, r, pos);
        pull(node, l, r);
    }
public:
    vector<int> longestRepeating(string s, string queryCharacters, vector<int>& queryIndices) {
        this->s = s;
        int n = s.size();
        pre.assign(4 * n, 0); suf.assign(4 * n, 0); best.assign(4 * n, 0);
        build(1, 0, n - 1);
        vector<int> res;
        for (size_t q = 0; q < queryIndices.size(); q++) {
            this->s[queryIndices[q]] = queryCharacters[q];
            update(1, 0, n - 1, queryIndices[q]);
            res.push_back(best[1]);
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(string s, string qc, vector<int>& qi) {
    vector<int> res;
    for (size_t q = 0; q < qi.size(); q++) {
        s[qi[q]] = qc[q]; int b = 0, c = 0;
        for (size_t i = 0; i < s.size(); i++) { c = (i && s[i] == s[i - 1]) ? c + 1 : 1; b = max(b, c); }
        res.push_back(b);
    }
    return res;
}
int main() {
    bool ok = true;
    vector<int> a = {1,3,3}, b = {2,1};
    if (Solution().longestRepeating("babacc", "bcb", a) != vector<int>{3,3,4}) { ok = false; cout << "FAIL 2213 ex1\n"; }
    if (Solution().longestRepeating("abyzz", "aa", b) != vector<int>{2,3}) { ok = false; cout << "FAIL 2213 ex2\n"; }
    mt19937 rng(20);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 1, k = rng() % 10 + 1; string s, qc; vector<int> qi;
        for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        for (int i = 0; i < k; i++) { qc += char('a' + rng() % 2); qi.push_back(rng() % n); }
        if (brute(s, qc, qi) != Solution().longestRepeating(s, qc, qi)) { ok = false; cout << "FAIL 2213 brute\n"; }
    }
    if (ok) cout << "OK 2213\n";
}
