// LC 1040 Moving Stones Until Consecutive II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> numMovesStonesII(vector<int>& stones) {
        sort(stones.begin(), stones.end());
        int n = stones.size();
        // max: the first move gives up one end gap; afterwards every empty slot inside can be used once
        int hi = max(stones[n - 1] - stones[1] - n + 2, stones[n - 2] - stones[0] - n + 2);
        // min: pick the length-n window [s[i], s[i]+n-1] holding the most stones; fill its gaps
        int lo = n;
        for (int i = 0, j = 0; j < n; j++) {
            while (stones[j] - stones[i] >= n) i++;           // keep stones[i..j] inside a length-n window
            int inside = j - i + 1;
            if (inside == n - 1 && stones[j] - stones[i] == n - 2)
                lo = min(lo, 2);                              // n-1 consecutive + one far stone: needs 2 moves
            else
                lo = min(lo, n - inside);
        }
        return {lo, hi};
    }
};
// ---- tests ----
// exhaustive game search: state = sorted positions; a move takes an endpoint strictly inside the others' span
map<vector<int>, pair<int,int>> memo;
pair<int,int> solve(const vector<int>& s) {
    auto it = memo.find(s); if (it != memo.end()) return it->second;
    int n = s.size(); int mn = INT_MAX, mx = -1; bool any = false;
    for (int e : {0, n - 1}) {
        vector<int> rest = s; rest.erase(rest.begin() + e);
        for (int p = rest.front() + 1; p < rest.back(); p++) {
            if (binary_search(rest.begin(), rest.end(), p)) continue;
            vector<int> t = rest; t.insert(lower_bound(t.begin(), t.end(), p), p);
            auto r = solve(t); any = true; mn = min(mn, r.first + 1); mx = max(mx, r.second + 1);
        }
    }
    pair<int,int> res = any ? make_pair(mn, mx) : make_pair(0, 0);
    return memo[s] = res;
}
int main() {
    bool ok = true;
    { vector<int> a{7,4,9}; ok &= Solution().numMovesStonesII(a) == vector<int>{1,2}; }
    { vector<int> a{6,5,4,3,10}; ok &= Solution().numMovesStonesII(a) == vector<int>{2,3}; }
    mt19937 rng(163);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 3 + rng() % 4; set<int> st; while ((int)st.size() < n) st.insert(1 + rng() % 12);
        vector<int> a(st.begin(), st.end()); auto r = solve(a); shuffle(a.begin(), a.end(), rng);
        if (Solution().numMovesStonesII(a) != vector<int>{r.first, r.second}) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1040" : "FAIL 1040") << "\n";
}
