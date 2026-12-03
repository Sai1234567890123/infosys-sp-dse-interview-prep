// LC 936 Stamping The Sequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> movesToStamp(string stamp, string target) {
        // Work backwards: "un-stamp" windows of target, turning them into '?' (wildcards).
        int m = stamp.size(), n = target.size(), W = n - m + 1;
        vector<vector<char>> differs(W, vector<char>(m, 0));   // differs[w][j]: target[w+j] != stamp[j] and not yet '?'
        vector<int> todo(W, 0);                  // how many positions in window w still block it
        vector<bool> done(n, false);             // position already turned into '?'
        vector<int> ans;
        queue<int> q;                            // positions that just became '?'
        auto stampWindow = [&](int w) {          // window w matches (with wildcards): un-stamp it
            ans.push_back(w);
            for (int p = w; p < w + m; p++) if (!done[p]) { done[p] = true; q.push(p); }
        };
        for (int w = 0; w < W; w++) {
            for (int j = 0; j < m; j++)
                if (target[w + j] != stamp[j]) { differs[w][j] = 1; todo[w]++; }
            if (todo[w] == 0) stampWindow(w);
        }
        while (!q.empty()) {
            int p = q.front(); q.pop();
            // position p is now a wildcard for every window covering it
            for (int w = max(0, p - m + 1); w <= min(W - 1, p); w++) {
                if (!differs[w][p - w]) continue;
                differs[w][p - w] = 0;
                if (--todo[w] == 0) stampWindow(w);
            }
        }
        for (bool d : done) if (!d) return {};
        reverse(ans.begin(), ans.end());         // the last un-stamp is the first real stamp
        return ans;
    }
};
// ---- tests ----
bool validMoves(const string& st, const string& tg, const vector<int>& mv) {
    if (mv.size() > 10 * tg.size()) return false;
    string s(tg.size(), '?');
    for (int p : mv) { if (p < 0 || p + st.size() > tg.size()) return false; for (size_t j = 0; j < st.size(); j++) s[p + j] = st[j]; }
    return s == tg;
}
bool feasible(const string& st, const string& tg) {   // forward BFS over all reachable strings
    set<string> seen; queue<string> q; string s0(tg.size(), '?'); q.push(s0); seen.insert(s0);
    while (!q.empty()) {
        string s = q.front(); q.pop(); if (s == tg) return true;
        for (size_t p = 0; p + st.size() <= tg.size(); p++) { string t = s; for (size_t j = 0; j < st.size(); j++) t[p + j] = st[j]; if (seen.insert(t).second) q.push(t); }
    }
    return false;
}
int main() {
    bool ok = true;
    ok &= validMoves("abc", "ababc", Solution().movesToStamp("abc", "ababc"));
    ok &= validMoves("abca", "aabcaca", Solution().movesToStamp("abca", "aabcaca"));
    if (!ok) { cout << "FAIL 936 examples\n"; return 0; }
    mt19937 rng(127);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 7, m = 1 + rng() % n; string st(m, 'a'), tg(n, 'a');
        for (auto& c : st) c = 'a' + rng() % 2;
        if (rng() % 2) { for (auto& c : tg) c = 'a' + rng() % 2; }
        else { tg.assign(n, '?'); for (int k = 0; k < 4 || tg.find('?') != string::npos; k++) { int p = rng() % (n - m + 1); for (int j = 0; j < m; j++) tg[p + j] = st[j]; if (k > 30) break; } if (tg.find('?') != string::npos) continue; }
        auto r = Solution().movesToStamp(st, tg);
        bool f = feasible(st, tg);
        if (f ? !validMoves(st, tg, r) : !r.empty()) { ok = false; break; }
    }
    { string st(500, 'a'), tg(1000, 'a'); for (int i = 0; i < 500; i++) st[i] = 'a' + i % 2; for (int i = 0; i < 1000; i++) tg[i] = 'a' + (i % 2);
      ok &= validMoves(st, tg, Solution().movesToStamp(st, tg)); }
    cout << (ok ? "OK 936" : "FAIL 936 brute") << "\n";
}
