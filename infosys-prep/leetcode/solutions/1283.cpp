// LC 1283 Find the Smallest Divisor Given a Threshold
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int smallestDivisor(vector<int>& nums, int threshold) {
        auto total = [&](int d) { long long s = 0; for (int x : nums) s += (x + d - 1) / d; return s; };   // sum of ceilings
        int lo = 1, hi = *max_element(nums.begin(), nums.end());   // d = max gives sum = n <= threshold
        while (lo < hi) {                       // the sum only falls as d grows
            int mid = lo + (hi - lo) / 2;
            if (total(mid) <= threshold) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,2,5,9}; ok &= Solution().smallestDivisor(a, 6) == 5; }
    { vector<int> a{44,22,33,11,1}; ok &= Solution().smallestDivisor(a, 5) == 44; }
    mt19937 rng(1283);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 6; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 50;
        int t = n + rng() % 60, e = 1;
        while (true) { long long s = 0; for (int x : a) s += (x + e - 1) / e; if (s <= t) break; e++; }
        if (Solution().smallestDivisor(a, t) != e) { ok = false; cout << "FAIL 1283 brute\n"; }
    }
    cout << (ok ? "OK 1283" : "FAIL 1283") << "\n";
}
