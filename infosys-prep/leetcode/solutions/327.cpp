// LC 327 Count of Range Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
    long long cnt = 0;
    int lo, hi;
    // sort P[l..r) and count pairs i<j with lo <= P[j]-P[i] <= hi
    void solve(vector<long long>& P, vector<long long>& tmp, int l, int r) {
        if (r - l <= 1) return;
        int m = (l + r) / 2;
        solve(P, tmp, l, m); solve(P, tmp, m, r);
        int a = m, b = m;                       // window in the sorted right half
        for (int i = l; i < m; i++) {
            while (a < r && P[a] - P[i] < lo) a++;
            while (b < r && P[b] - P[i] <= hi) b++;
            cnt += b - a;
        }
        merge(P.begin() + l, P.begin() + m, P.begin() + m, P.begin() + r, tmp.begin() + l);
        copy(tmp.begin() + l, tmp.begin() + r, P.begin() + l);
    }
public:
    int countRangeSum(vector<int>& nums, int lower, int upper) {
        int n = nums.size();
        vector<long long> P(n + 1, 0), tmp(n + 1);
        for (int i = 0; i < n; i++) P[i + 1] = P[i] + nums[i];   // long long: sums overflow int
        lo = lower; hi = upper; cnt = 0;
        solve(P, tmp, 0, n + 1);
        return (int)cnt;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{-2,5,-1}; ok &= Solution().countRangeSum(a, -2, 2) == 3; }
    { vector<int> a{0}; ok &= Solution().countRangeSum(a, 0, 0) == 1; }
    { vector<int> a{INT_MAX, INT_MAX, INT_MIN}; ok &= Solution().countRangeSum(a, -5, 5) == 1; }
    mt19937 rng(327);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 11) - 5;
        int lo = (int)(rng() % 11) - 5, hi = lo + rng() % 6;
        int e = 0;
        for (int i = 0; i < n; i++) { long long s = 0; for (int j = i; j < n; j++) { s += a[j]; e += s >= lo && s <= hi; } }
        if (Solution().countRangeSum(a, lo, hi) != e) { ok = false; cout << "FAIL 327 brute\n"; }
    }
    cout << (ok ? "OK 327" : "FAIL 327") << "\n";
}
