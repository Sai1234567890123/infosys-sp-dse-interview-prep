// LC 3093 Longest Common Suffix Queries
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> stringIndices(vector<string>& wordsContainer, vector<string>& wordsQuery) {
        vector<array<int,26>> nxt(1);           // trie of reversed container words
        vector<int> best(1, -1);                // best container index for each node
        nxt[0].fill(-1);
        auto& W = wordsContainer;
        auto better = [&](int i, int j) {       // is word i a better pick than word j?
            if (j == -1) return true;
            if (W[i].size() != W[j].size()) return W[i].size() < W[j].size();
            return i < j;
        };
        for (int i = 0; i < (int)W.size(); i++) {
            int u = 0;
            if (better(i, best[0])) best[0] = i;            // empty suffix: shortest word overall
            for (int k = (int)W[i].size() - 1; k >= 0; k--) {
                int ch = W[i][k] - 'a';
                if (nxt[u][ch] == -1) {
                    nxt[u][ch] = nxt.size();
                    nxt.push_back({}); nxt.back().fill(-1); best.push_back(-1);
                }
                u = nxt[u][ch];
                if (better(i, best[u])) best[u] = i;
            }
        }
        vector<int> ans;
        for (auto& q : wordsQuery) {
            int u = 0;                          // walk as deep as the suffix matches
            for (int k = (int)q.size() - 1; k >= 0 && nxt[u][q[k] - 'a'] != -1; k--) u = nxt[u][q[k] - 'a'];
            ans.push_back(best[u]);
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<string> c{"abcd","bcd","xbcd"}, q{"cd","bcd","xyz"}; ok &= Solution().stringIndices(c, q) == vector<int>({1,1,1}); }
    { vector<string> c{"abcdefgh","poiuygh","ghghgh"}, q{"gh","acbfgh","acbfegh"}; ok &= Solution().stringIndices(c, q) == vector<int>({2,0,2}); }
    mt19937 rng(3093);
    auto rs = [&]() { int m = 1 + rng() % 4; string t; for (int i = 0; i < m; i++) t += char('a' + rng() % 2); return t; };
    for (int it = 0; it < 300 && ok; it++) {
        int a = 1 + rng() % 6, b = 1 + rng() % 6;
        vector<string> c(a), q(b); for (auto& s : c) s = rs(); for (auto& s : q) s = rs();
        vector<int> e;
        for (auto& s : q) {
            int bi = -1, bl = -1;
            for (int i = 0; i < a; i++) {
                int l = 0; while (l < (int)s.size() && l < (int)c[i].size() && s[s.size() - 1 - l] == c[i][c[i].size() - 1 - l]) l++;
                if (l > bl || (l == bl && c[i].size() < c[bi].size())) { bl = l; bi = i; }
            }
            e.push_back(bi);
        }
        if (Solution().stringIndices(c, q) != e) { ok = false; cout << "FAIL 3093 brute\n"; }
    }
    cout << (ok ? "OK 3093" : "FAIL 3093") << "\n";
}
