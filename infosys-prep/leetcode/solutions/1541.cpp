// LC 1541 Minimum Insertions to Balance a Parentheses String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minInsertions(string s) {
        int ins = 0;    // insertions made so far
        int need = 0;   // ')' still needed to close the open '('s
        for (char c : s) {
            if (c == '(') {
                if (need % 2 == 1) { ins++; need--; }  // a '))' was left half done: finish it with one ')'
                need += 2;
            } else {
                need--;
                if (need < 0) { ins++; need += 2; }    // no open '(' for this ')': insert one '(' (it needs one more ')')
            }
        }
        return ins + need;   // close whatever is still open
    }
};
// ---- tests ----
int brute(string s) {   // 0-1 BFS over (position, open, half-pair) states
    int n = s.size(), M = 2 * n + 3; const int INF = 1e9;
    vector<int> d((n + 1) * M * 2, INF); auto id = [&](int i, int o, int h) { return (i * M + o) * 2 + h; };
    deque<array<int,4>> dq; d[id(0,0,0)] = 0; dq.push_back({0,0,0,0});
    while (!dq.empty()) { auto [c, i, o, h] = dq.front(); dq.pop_front(); if (c > d[id(i,o,h)]) continue;
        auto go = [&](int ni, int no, int nh, int w) { if (no < 0 || no >= M) return; int k = id(ni,no,nh); if (c + w < d[k]) { d[k] = c + w; if (w) dq.push_back({c+w,ni,no,nh}); else dq.push_front({c+w,ni,no,nh}); } };
        auto close = [&](int ni, int w) { if (h) go(ni, o, 0, w); else if (o > 0) go(ni, o - 1, 1, w); };
        if (!h) { go(i, o + 1, 0, 1); }
        close(i, 1);              // insert '(' or ')'
        if (i < n) { if (s[i] == '(') { if (!h) go(i + 1, o + 1, 0, 0); } else close(i + 1, 0); }
    }
    return d[id(n,0,0)];
}
int main() {
    bool ok = true;
    auto chk = [&](string s, int exp) { int r = Solution().minInsertions(s); if (r != exp) { ok = false; printf("FAIL 1541 %s got %d exp %d\n", s.c_str(), r, exp); } };
    chk("(()))", 1); chk("())", 0); chk("))())(", 3);
    mt19937 rng(12);
    for (int t = 0; t < 500; t++) { int n = rng() % 12 + 1; string s; for (int i = 0; i < n; i++) s += "()"[rng() % 2]; chk(s, brute(s)); }
    if (ok) puts("OK 1541");
}
