// LC 710 Random Pick with Blacklist
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int m;                                             // number of allowed values
    unordered_map<int, int> remap;                     // blacklisted value < m -> allowed value >= m
    mt19937 rng{random_device{}()};
public:
    Solution(int n, vector<int>& blacklist) {
        m = n - (int)blacklist.size();
        unordered_set<int> black(blacklist.begin(), blacklist.end());
        int w = m;                                     // scan for allowed values in [m, n)
        for (int b : blacklist) {
            if (b >= m) continue;                      // already outside the pick range
            while (black.count(w)) w++;
            remap[b] = w++;                            // each bad slot in [0, m) gets a distinct good value
        }
    }
    int pick() {
        int x = uniform_int_distribution<int>(0, m - 1)(rng);   // one random call
        auto it = remap.find(x);
        return it == remap.end() ? x : it->second;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    {   // Example 1: every pick must be in {0,1,4,6}, and all four must be roughly equally likely
        vector<int> bl{2,3,5}; Solution s(7, bl);
        map<int,int> cnt; for (int i = 0; i < 40000; i++) cnt[s.pick()]++;
        ok &= cnt.size() == 4 && cnt.count(0) && cnt.count(1) && cnt.count(4) && cnt.count(6);
        for (auto& [v, c] : cnt) ok &= c > 9000 && c < 11000;
    }
    mt19937 rng(103);
    for (int it = 0; it < 200 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> all(n); iota(all.begin(), all.end(), 0); shuffle(all.begin(), all.end(), rng);
        vector<int> bl(all.begin(), all.begin() + rng() % n);          // blacklist size <= n-1
        set<int> allowed; for (int v = 0; v < n; v++) if (!count(bl.begin(), bl.end(), v)) allowed.insert(v);
        Solution s(n, bl); set<int> seen;
        for (int k = 0; k < 400; k++) { int x = s.pick(); if (!allowed.count(x)) { ok = false; break; } seen.insert(x); }
        if (seen != allowed) ok = false;               // every allowed value shows up
    }
    { vector<int> bl{0, 999999999}; Solution s(1000000000, bl); for (int k = 0; k < 1000; k++) { int x = s.pick(); ok &= x >= 1 && x < 999999999; } }
    cout << (ok ? "OK 710" : "FAIL 710") << "\n";
}
