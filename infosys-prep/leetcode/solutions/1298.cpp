// LC 1298 Maximum Candies You Can Get from Boxes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxCandies(vector<int>& status, vector<int>& candies, vector<vector<int>>& keys, vector<vector<int>>& containedBoxes, vector<int>& initialBoxes) {
        int n = status.size();
        vector<char> have(n, 0), hasKey(n, 0), used(n, 0);
        queue<int> q;   // boxes we hold AND can open, not yet opened
        auto tryOpen = [&](int b) {
            if (have[b] && !used[b] && (status[b] || hasKey[b])) { used[b] = 1; q.push(b); }
        };
        for (int b : initialBoxes) { have[b] = 1; tryOpen(b); }
        int total = 0;
        while (!q.empty()) {
            int b = q.front(); q.pop();
            total += candies[b];
            for (int k : keys[b]) { hasKey[k] = 1; tryOpen(k); }               // a new key may unlock a held box
            for (int c : containedBoxes[b]) { have[c] = 1; tryOpen(c); }       // a new box may already be openable
        }
        return total;
    }
};
// ---- tests ----
int brute(vector<int> st, vector<int>& cand, vector<vector<int>>& keys, vector<vector<int>>& cont, vector<int>& init) {
    int n = st.size(); vector<int> have(n, 0), opened(n, 0); int tot = 0;
    for (int b : init) have[b] = 1;
    bool changed = true;
    while (changed) {                         // keep sweeping until nothing new opens
        changed = false;
        for (int b = 0; b < n; b++) if (have[b] && !opened[b] && st[b]) {
            opened[b] = 1; changed = true; tot += cand[b];
            for (int k : keys[b]) st[k] = 1;
            for (int c : cont[b]) have[c] = 1;
        }
    }
    return tot;
}
int main() {
    bool ok = true;
    { vector<int> s{1,0,1,0}, c{7,5,4,100}, ib{0}; vector<vector<int>> k{{},{},{1},{}}, cb{{1,2},{3},{},{}};
      ok &= Solution().maxCandies(s, c, k, cb, ib) == 16; }
    { vector<int> s{1,0,0,0,0,0}, c{1,1,1,1,1,1}, ib{0}; vector<vector<int>> k{{1,2,3,4,5},{},{},{},{},{}}, cb{{1,2,3,4,5},{},{},{},{},{}};
      ok &= Solution().maxCandies(s, c, k, cb, ib) == 6; }
    mt19937 rng(11);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8;
        vector<int> s(n), c(n); for (int i = 0; i < n; i++) { s[i] = rng() % 2; c[i] = 1 + rng() % 20; }
        vector<vector<int>> k(n), cb(n); vector<int> ib;
        for (int b = 0; b < n; b++) {            // each box sits in at most one place
            int where = rng() % (n + 2);
            if (where == n) ib.push_back(b); else if (where < n && where != b) cb[where].push_back(b);
        }
        for (int b = 0; b < n; b++) for (int j = 0; j < n; j++) if (rng() % 4 == 0) k[b].push_back(j);
        if (Solution().maxCandies(s, c, k, cb, ib) != brute(s, c, k, cb, ib)) ok = false;
    }
    cout << (ok ? "OK 1298" : "FAIL 1298") << "\n";
}
