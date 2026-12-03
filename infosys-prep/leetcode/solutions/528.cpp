// LC 528 Random Pick with Weight
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<long long> pre;          // pre[i] = w[0] + ... + w[i]
    mt19937 rng{random_device{}()};
public:
    Solution(vector<int>& w) {
        long long s = 0;
        for (int x : w) { s += x; pre.push_back(s); }
    }

    int pickIndex() {
        long long k = rng() % pre.back() + 1;                          // uniform in [1, total]
        // first prefix sum >= k: index i owns the k values (pre[i-1], pre[i]]
        return lower_bound(pre.begin(), pre.end(), k) - pre.begin();
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    {
        vector<int> w = {1}; Solution s(w);
        if (s.pickIndex() != 0) { ok = false; cout << "FAIL 528 ex1\n"; }
    }
    {
        vector<int> w = {1,3}; Solution s(w);
        for (int t = 0; t < 5; t++) { int x = s.pickIndex(); if (x < 0 || x > 1) { ok = false; cout << "FAIL 528 ex2\n"; } }
    }
    // frequency check against w[i] / sum
    {
        vector<int> w = {1,3,6,10}; Solution s(w);
        int T = 200000; vector<int> cnt(4, 0);
        for (int t = 0; t < T; t++) cnt[s.pickIndex()]++;
        for (int i = 0; i < 4; i++) { double expc = (double)T * w[i] / 20; if (fabs(cnt[i] - expc) > 0.05 * expc + 200) ok = false; }
        if (!ok) cout << "FAIL 528 frequency\n";
    }
    if (ok) cout << "OK 528\n";
}
