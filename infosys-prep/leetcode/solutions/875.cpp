// LC 875 Koko Eating Bananas
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minEatingSpeed(vector<int>& piles, int h) {
        auto hours = [&](int k) { long long s = 0; for (int p : piles) s += (p + k - 1) / k; return s; };   // ceil per pile
        int lo = 1, hi = *max_element(piles.begin(), piles.end());   // speed = max pile takes n <= h hours
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (hours(mid) <= h) hi = mid;      // fast enough: try slower
            else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{3,6,7,11}; ok &= Solution().minEatingSpeed(a, 8) == 4; }
    { vector<int> a{30,11,23,4,20}; ok &= Solution().minEatingSpeed(a, 5) == 30; }
    { vector<int> a{30,11,23,4,20}; ok &= Solution().minEatingSpeed(a, 6) == 23; }
    mt19937 rng(875);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 5; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 30;
        int h = n + rng() % 40, e = 1;
        while (true) { long long s = 0; for (int p : a) s += (p + e - 1) / e; if (s <= h) break; e++; }
        if (Solution().minEatingSpeed(a, h) != e) { ok = false; cout << "FAIL 875 brute\n"; }
    }
    cout << (ok ? "OK 875" : "FAIL 875") << "\n";
}
