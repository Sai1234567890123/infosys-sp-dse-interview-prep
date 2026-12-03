// LC 3266 Final Array State After K Multiplication Operations II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    const long long MOD = 1e9 + 7;
    long long pw(long long b, long long e) { long long r = 1; b %= MOD; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }
public:
    vector<int> getFinalState(vector<int>& nums, int k, int multiplier) {
        int n = nums.size();
        if (multiplier == 1) return nums;
        typedef pair<long long,int> P;          // (value, index): smallest value, then smallest index
        priority_queue<P, vector<P>, greater<P>> pq;
        long long mx = 0;
        for (int i = 0; i < n; i++) { pq.push({nums[i], i}); mx = max(mx, (long long)nums[i]); }
        // phase 1: simulate until multiplying the minimum would overtake the maximum
        while (k > 0 && pq.top().first * multiplier <= mx) {
            auto [v, i] = pq.top(); pq.pop();
            pq.push({v * multiplier, i}); k--;
        }
        // phase 2: from now on the operations go round-robin in (value, index) order
        vector<P> v;
        while (!pq.empty()) { v.push_back(pq.top()); pq.pop(); }   // sorted ascending
        long long full = pw(multiplier, k / n);
        vector<int> res(n);
        for (int j = 0; j < n; j++) {
            long long val = v[j].first % MOD * full % MOD;
            if (j < k % n) val = val * multiplier % MOD;           // the first k%n get one extra
            res[v[j].second] = (int)val;
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{2,1,3,5,6}; ok &= Solution().getFinalState(a, 5, 2) == vector<int>({8,4,6,5,6}); }
    { vector<int> a{100000,2000}; ok &= Solution().getFinalState(a, 2, 1000000) == vector<int>({999999307,999999993}); }
    mt19937 rng(3266);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 5, k = 1 + rng() % 20, m = 1 + rng() % 3;
        vector<int> a(n); for (auto& x : a) x = 1 + rng() % 10;
        vector<long long> b(a.begin(), a.end());
        for (int t = 0; t < k; t++) { int bi = 0; for (int i = 1; i < n; i++) if (b[i] < b[bi]) bi = i; b[bi] *= m; }
        vector<int> e(n); for (int i = 0; i < n; i++) e[i] = b[i] % 1000000007;
        if (Solution().getFinalState(a, k, m) != e) { ok = false; cout << "FAIL 3266 brute\n"; }
    }
    cout << (ok ? "OK 3266" : "FAIL 3266") << "\n";
}
