// LC 2127 Maximum Employees to Be Invited to a Meeting
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumInvitations(vector<int>& favorite) {
        int n = favorite.size();
        // functional graph i -> favorite[i]: each component is one cycle with trees hanging into it
        vector<int> indeg(n, 0), chain(n, 1);   // chain[v] = longest path of people ending at v (v included)
        for (int f : favorite) indeg[f]++;
        queue<int> q;
        for (int i = 0; i < n; i++) if (indeg[i] == 0) q.push(i);
        vector<bool> onCycle(n, true);
        while (!q.empty()) {                     // peel tree nodes (topological order); what remains are cycles
            int u = q.front(); q.pop();
            onCycle[u] = false;
            int v = favorite[u];
            chain[v] = max(chain[v], chain[u] + 1);
            if (--indeg[v] == 0) q.push(v);
        }
        int bigCycle = 0, pairsTotal = 0;
        for (int i = 0; i < n; i++) {
            if (!onCycle[i]) continue;
            int len = 0, v = i;
            while (onCycle[v]) { onCycle[v] = false; v = favorite[v]; len++; }   // walk and clear the cycle
            if (len == 2) pairsTotal += chain[i] + chain[favorite[i]];  // mutual pair + longest arm on each side
            else bigCycle = max(bigCycle, len);                         // a longer cycle must sit alone
        }
        return max(bigCycle, pairsTotal);        // all 2-cycle "lines" can share the table
    }
};
// ---- tests ----
int brute(vector<int>& f) {
    int n = f.size(), best = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        vector<int> v; for (int i = 0; i < n; i++) if (mask >> i & 1) v.push_back(i);
        int s = v.size(); if (s < 2 || s <= best) continue;
        bool found = false;
        sort(v.begin() + 1, v.end());
        do {
            bool good = true;
            for (int i = 0; i < s && good; i++) { int L = v[(i + s - 1) % s], R = v[(i + 1) % s]; if (f[v[i]] != L && f[v[i]] != R) good = false; }
            if (good) { found = true; break; }
        } while (next_permutation(v.begin() + 1, v.end()));
        if (found) best = s;
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> f, int exp) { int r = Solution().maximumInvitations(f); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({2,2,1,2}, 3);
    chk({1,2,0}, 3);
    chk({3,0,1,4,1}, 4);
    mt19937 rng(103);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 7; vector<int> f(n);
        for (int i = 0; i < n; i++) { do f[i] = rng() % n; while (f[i] == i); }
        chk(f, brute(f));
    }
    cout << (ok ? "OK 2127" : "FAIL 2127") << "\n";
}
