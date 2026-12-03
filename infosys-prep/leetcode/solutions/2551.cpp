// LC 2551 Put Marbles in Bags
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long putMarbles(vector<int>& weights, int k) {
        int n = weights.size();
        // a cut between i and i+1 adds weights[i] + weights[i+1] to the score
        // (first and last marble are always counted, so they cancel in max - min)
        vector<long long> pairs;
        for (int i = 0; i + 1 < n; i++) pairs.push_back((long long)weights[i] + weights[i + 1]);
        sort(pairs.begin(), pairs.end());
        long long diff = 0;
        for (int t = 0; t < k - 1; t++)                       // choose k-1 cuts
            diff += pairs[pairs.size() - 1 - t] - pairs[t];  // largest cuts minus smallest cuts
        return diff;
    }
};
// ---- tests ----
long long brute(vector<int> w, int k) {
    int n = w.size(); long long mx = LLONG_MIN, mn = LLONG_MAX;
    for (int mask = 0; mask < (1 << (n - 1)); mask++) {   // bit i set = cut after marble i
        if (__builtin_popcount(mask) != k - 1) continue;
        long long sc = 0; int start = 0;
        for (int i = 0; i < n; i++) if (i == n - 1 || (mask >> i & 1)) { sc += w[start] + w[i]; start = i + 1; }
        mx = max(mx, sc); mn = min(mn, sc);
    }
    return mx - mn;
}
int main() {
    bool ok = true;
    { vector<int> w{1,3,5,1}; ok &= Solution().putMarbles(w, 2) == 4; }
    { vector<int> w{1,3}; ok &= Solution().putMarbles(w, 2) == 0; }
    mt19937 rng(2551);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8, k = 1 + rng() % n; vector<int> w(n);
        for (auto &x : w) x = 1 + rng() % 20;
        vector<int> c = w;
        if (Solution().putMarbles(c, k) != brute(w, k)) { ok = false; cout << "FAIL 2551 brute\n"; }
    }
    cout << (ok ? "OK 2551" : "FAIL 2551") << "\n";
}
