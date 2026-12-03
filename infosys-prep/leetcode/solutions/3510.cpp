// LC 3510 Minimum Pair Removal to Sort Array II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumPairRemoval(vector<int>& nums) {
        int n = nums.size();
        vector<long long> a(nums.begin(), nums.end());   // merged sums can reach 1e14
        vector<int> prv(n), nxt(n);                      // doubly linked list of live indices
        for (int i = 0; i < n; i++) { prv[i] = i - 1; nxt[i] = i + 1 < n ? i + 1 : -1; }
        set<pair<long long, int>> pairs;                 // (sum of pair, left index): min sum, then leftmost
        int bad = 0;                                     // number of adjacent pairs with a[i] > a[next]
        for (int i = 0; i + 1 < n; i++) {
            pairs.insert({a[i] + a[i + 1], i});
            if (a[i] > a[i + 1]) bad++;
        }
        // helpers that add/remove the pair starting at live index i (if it has a right neighbour)
        auto rem = [&](int i) {
            if (i < 0 || nxt[i] < 0) return;
            int j = nxt[i];
            pairs.erase({a[i] + a[j], i});
            if (a[i] > a[j]) bad--;
        };
        auto add = [&](int i) {
            if (i < 0 || nxt[i] < 0) return;
            int j = nxt[i];
            pairs.insert({a[i] + a[j], i});
            if (a[i] > a[j]) bad++;
        };
        int ops = 0;
        while (bad > 0) {
            int i = pairs.begin()->second, j = nxt[i];   // pair to merge: i absorbs j
            rem(prv[i]); rem(i); rem(j);                 // drop every pair touching i or j
            a[i] += a[j];
            nxt[i] = nxt[j];
            if (nxt[j] >= 0) prv[nxt[j]] = i;
            add(prv[i]); add(i);                          // re-add the two new neighbouring pairs
            ops++;
        }
        return ops;
    }
};
// ---- tests ----
int brute(vector<int> v) {
    vector<long long> a(v.begin(), v.end()); int ops = 0;
    auto sorted = [&]() { for (size_t i = 1; i < a.size(); i++) if (a[i - 1] > a[i]) return false; return true; };
    while (!sorted()) {
        size_t bi = 0; for (size_t i = 1; i + 1 < a.size(); i++) if (a[i] + a[i + 1] < a[bi] + a[bi + 1]) bi = i;
        a[bi] += a[bi + 1]; a.erase(a.begin() + bi + 1); ops++;
    }
    return ops;
}
int main() {
    bool ok = true;
    { vector<int> a{5,2,3,1}; if (Solution().minimumPairRemoval(a) != 2) ok = false; }
    { vector<int> a{1,2,2}; if (Solution().minimumPairRemoval(a) != 0) ok = false; }
    mt19937 rng(41);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 11) - 5;
        if (brute(a) != Solution().minimumPairRemoval(a)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3510" : "FAIL 3510") << "\n";
}
