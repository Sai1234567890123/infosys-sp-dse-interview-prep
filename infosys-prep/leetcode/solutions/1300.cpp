// LC 1300 Sum of Mutated Array Closest to Target
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findBestValue(vector<int>& arr, int target) {
        auto capped = [&](int v) {                  // sum after replacing values > v by v
            long long s = 0;
            for (int a : arr) s += min(a, v);
            return s;
        };
        int lo = 0, hi = *max_element(arr.begin(), arr.end());
        // capped(v) never decreases, so binary search the smallest v with capped(v) >= target
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (capped(mid) >= target) hi = mid; else lo = mid + 1;
        }
        // the best value is lo or lo-1 (just below the crossing); ties go to the smaller value
        if (lo > 0 && llabs(capped(lo - 1) - target) <= llabs(capped(lo) - target)) return lo - 1;
        return lo;
    }
};
// ---- tests ----
int brute(const vector<int>& a, int t) {
    int mx = *max_element(a.begin(), a.end()), best = 0; long long bd = LLONG_MAX;
    for (int v = 0; v <= mx; v++) { long long s = 0; for (int x : a) s += min(x, v); if (llabs(s - t) < bd) { bd = llabs(s - t); best = v; } }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{4,9,3}; ok &= Solution().findBestValue(a, 10) == 3; }
    { vector<int> a{2,3,5}; ok &= Solution().findBestValue(a, 10) == 5; }
    { vector<int> a{60864,25176,27249,21296,20204}; ok &= Solution().findBestValue(a, 56803) == 11361; }
    mt19937 rng(149);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 6; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 30;
        int t = 1 + rng() % 120;
        if (Solution().findBestValue(a, t) != brute(a, t)) { ok = false; }
    }
    cout << (ok ? "OK 1300" : "FAIL 1300") << "\n";
}
