// LC 127 Word Ladder
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> unused(wordList.begin(), wordList.end());   // words not yet reached
        if (!unused.count(endWord)) return 0;
        queue<string> q;
        q.push(beginWord);
        unused.erase(beginWord);
        for (int len = 1; !q.empty(); len++) {           // BFS level = number of words in the sequence
            for (int sz = q.size(); sz > 0; sz--) {
                string w = q.front(); q.pop();
                if (w == endWord) return len;
                for (size_t i = 0; i < w.size(); i++) {  // try every one-letter change
                    char orig = w[i];
                    for (char c = 'a'; c <= 'z'; c++) {
                        if (c == orig) continue;
                        w[i] = c;
                        auto it = unused.find(w);
                        if (it != unused.end()) { q.push(w); unused.erase(it); }   // mark visited on push
                    }
                    w[i] = orig;
                }
            }
        }
        return 0;
    }
};
// ---- tests ----
int brute(string b, string e, vector<string> words) {   // explicit graph + BFS
    vector<string> all{b}; for (auto& w : words) if (w != b) all.push_back(w);
    int n = all.size(); vector<int> d(n, -1); d[0] = 1; queue<int> q; q.push(0);
    auto adj = [](const string& x, const string& y) { int c = 0; for (size_t i = 0; i < x.size(); i++) c += x[i] != y[i]; return c == 1; };
    bool inList = find(words.begin(), words.end(), e) != words.end(); if (!inList) return 0;
    while (!q.empty()) { int u = q.front(); q.pop(); if (all[u] == e) return d[u]; for (int v = 0; v < n; v++) if (d[v] < 0 && adj(all[u], all[v])) { d[v] = d[u] + 1; q.push(v); } }
    return 0;
}
int main() {
    bool ok = true;
    { vector<string> w{"hot","dot","dog","lot","log","cog"}; ok &= Solution().ladderLength("hit", "cog", w) == 5; }
    { vector<string> w{"hot","dot","dog","lot","log"}; ok &= Solution().ladderLength("hit", "cog", w) == 0; }
    mt19937 rng(39);
    for (int it = 0; it < 400 && ok; it++) {
        int L = 1 + rng() % 3; auto rw = [&]() { string s(L, 'a'); for (auto& c : s) c = 'a' + rng() % 3; return s; };
        set<string> ws; int cnt = 1 + rng() % 12; while ((int)ws.size() < cnt && (int)ws.size() < (int)pow(3, L)) ws.insert(rw());
        vector<string> w(ws.begin(), ws.end()); string b = rw(), e = rw(); if (b == e) continue;
        if (Solution().ladderLength(b, e, w) != brute(b, e, w)) ok = false;
    }
    cout << (ok ? "OK 127" : "FAIL 127") << "\n";
}
