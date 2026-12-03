// LC 2517 Maximum Tastiness of Candy Basket
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumTastiness(vector<int>& price, int k) {
        sort(price.begin(), price.end());
        // can we pick k candies with every adjacent (sorted) gap >= d? greedy: take the earliest possible
        auto can = [&](int d) {
            int cnt = 1, last = price[0];
            for (size_t i = 1; i < price.size(); i++)
                if (price[i] - last >= d) { cnt++; last = price[i]; if (cnt >= k) return true; }
            return cnt >= k;
        };
        int lo = 0, hi = (price.back() - price[0]) / (k - 1);   // answer is in [lo, hi]
        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;
            if (can(mid)) lo = mid; else hi = mid - 1;   // feasibility is monotone in d
        }
        return lo;
    }
};
// ---- tests ----
int brute(vector<int> p, int k) {
    int n = p.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) {
        if (__builtin_popcount(m) != k) continue;
        vector<int> v; for (int i = 0; i < n; i++) if (m >> i & 1) v.push_back(p[i]);
        sort(v.begin(), v.end()); int t = INT_MAX;
        for (int i = 1; i < k; i++) t = min(t, v[i] - v[i-1]);
        best = max(best, t);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> p{13,5,1,8,21,2}; ok &= Solution().maximumTastiness(p, 3) == 8; }
    { vector<int> p{1,3,1}; ok &= Solution().maximumTastiness(p, 2) == 2; }
    { vector<int> p{7,7,7,7}; ok &= Solution().maximumTastiness(p, 2) == 0; }
    mt19937 rng(11);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 9, k = 2 + rng() % (n - 1); vector<int> p(n); for (auto &x : p) x = 1 + rng() % 40;
        vector<int> q = p;
        if (Solution().maximumTastiness(q, k) != brute(p, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2517" : "FAIL 2517") << "\n";
}
