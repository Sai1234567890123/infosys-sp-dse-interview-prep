// LC 212 Word Search II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    struct Trie { int next[26]; int word = -1; int left = 0; Trie() { fill(next, next + 26, -1); } };
    vector<Trie> t;                                  // t[0] is the root; left = words below not found yet
    vector<string> res;
    void dfs(vector<vector<char>>& b, int i, int j, int node, vector<string>& words) {
        char c = b[i][j];
        if (c == '#' || t[node].next[c - 'a'] == -1) return;     // used cell, or no word has this prefix
        node = t[node].next[c - 'a'];
        if (t[node].left == 0) return;                           // everything below was already found
        if (t[node].word >= 0) {                                 // report the word once
            const string& w = words[t[node].word];
            res.push_back(w); t[node].word = -1;
            int v = 0; t[v].left--;                              // walk root -> word end, one less to find
            for (char ch : w) { v = t[v].next[ch - 'a']; t[v].left--; }
        }
        b[i][j] = '#';                                           // mark as used on this path
        int di[4] = {-1,1,0,0}, dj[4] = {0,0,-1,1};
        for (int d = 0; d < 4; d++) {
            int a = i + di[d], c2 = j + dj[d];
            if (a >= 0 && a < (int)b.size() && c2 >= 0 && c2 < (int)b[0].size()) dfs(b, a, c2, node, words);
        }
        b[i][j] = c;                                             // backtrack
    }
public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        t.assign(1, Trie()); res.clear();
        for (int w = 0; w < (int)words.size(); w++) {            // build a trie of all words
            int node = 0; t[0].left++;
            for (char c : words[w]) {
                if (t[node].next[c - 'a'] == -1) { t[node].next[c - 'a'] = t.size(); t.push_back(Trie()); }
                node = t[node].next[c - 'a'];
                t[node].left++;
            }
            t[node].word = w;
        }
        for (int i = 0; i < (int)board.size(); i++)
            for (int j = 0; j < (int)board[0].size(); j++) dfs(board, i, j, 0, words);
        return res;
    }
};
// ---- tests ----
bool find1(vector<vector<char>>& b, const string& w, int i, int j, int k) {
    if (i < 0 || j < 0 || i >= (int)b.size() || j >= (int)b[0].size() || b[i][j] != w[k]) return false;
    if (k + 1 == (int)w.size()) return true;
    char c = b[i][j]; b[i][j] = '#';
    bool r = find1(b, w, i+1, j, k+1) || find1(b, w, i-1, j, k+1) || find1(b, w, i, j+1, k+1) || find1(b, w, i, j-1, k+1);
    b[i][j] = c; return r;
}
vector<string> brute(vector<vector<char>> b, vector<string>& words) {
    vector<string> r;
    for (auto &w : words) { bool f = false; for (int i = 0; i < (int)b.size() && !f; i++) for (int j = 0; j < (int)b[0].size() && !f; j++) f = find1(b, w, i, j, 0); if (f) r.push_back(w); }
    sort(r.begin(), r.end()); return r;
}
vector<vector<char>> mk(vector<string> v) { vector<vector<char>> b; for (auto &s : v) b.push_back(vector<char>(s.begin(), s.end())); return b; }
vector<string> sorted(vector<string> v) { sort(v.begin(), v.end()); return v; }
int main() {
    bool ok = true;
    { auto b = mk({"oaan","etae","ihkr","iflv"}); vector<string> w{"oath","pea","eat","rain"}; ok &= sorted(Solution().findWords(b, w)) == vector<string>({"eat","oath"}); }
    { auto b = mk({"ab","cd"}); vector<string> w{"abcb"}; ok &= Solution().findWords(b, w).empty(); }
    mt19937 rng(34);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 4, n = 1 + rng() % 4; vector<vector<char>> b(m, vector<char>(n)); for (auto &r : b) for (auto &x : r) x = 'a' + rng() % 3;
        set<string> ws; int k = 1 + rng() % 10; while ((int)ws.size() < k) { int l = 1 + rng() % 5; string s; for (int i = 0; i < l; i++) s += char('a' + rng() % 3); ws.insert(s); }
        vector<string> w(ws.begin(), ws.end());
        if (sorted(Solution().findWords(b, w)) != brute(b, w)) ok = false;
    }
    cout << (ok ? "OK 212" : "FAIL 212") << "\n";
}
