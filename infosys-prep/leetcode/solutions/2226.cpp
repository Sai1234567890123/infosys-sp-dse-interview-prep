// LC 2226 Maximum Candies Allocated to K Children
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumCandies(vector<int>& candies, long long k) {
        auto kids = [&](int c) { long long s = 0; for (int x : candies) s += x / c; return s; };   // piles of size c
        int lo = 0, hi = *max_element(candies.begin(), candies.end());
        while (lo < hi) {                       // find the largest c with kids(c) >= k
            int mid = lo + (hi - lo + 1) / 2;   // round up so lo = mid always moves
            if (kids(mid) >= k) lo = mid;
            else hi = mid - 1;
        }
        return lo;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{5,8,6}; ok &= Solution().maximumCandies(a, 3) == 5; }
    { vector<int> a{2,5}; ok &= Solution().maximumCandies(a, 11) == 0; }
    mt19937 rng(2226);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 5; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 30;
        long long k = 1 + rng() % 40; int e = 0;
        for (int c = 1; c <= 30; c++) { long long s = 0; for (int x : a) s += x / c; if (s >= k) e = c; }
        if (Solution().maximumCandies(a, k) != e) { ok = false; cout << "FAIL 2226 brute\n"; }
    }
    cout << (ok ? "OK 2226" : "FAIL 2226") << "\n";
}
