// LC 1760 Minimum Limit of Balls in a Bag
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumSize(vector<int>& nums, int maxOperations) {
        // splits needed so every bag has at most c balls: ceil(x/c) - 1 per bag
        auto ops = [&](int c) { long long s = 0; for (int x : nums) s += (x - 1) / c; return s; };
        int lo = 1, hi = *max_element(nums.begin(), nums.end());
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (ops(mid) <= maxOperations) hi = mid;   // penalty mid is reachable
            else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{9}; ok &= Solution().minimumSize(a, 2) == 3; }
    { vector<int> a{2,4,8,2}; ok &= Solution().minimumSize(a, 4) == 2; }
    mt19937 rng(1760);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 5, mo = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 30;
        int e = 1; while (true) { long long s = 0; for (int x : a) s += (x - 1) / e; if (s <= mo) break; e++; }
        if (Solution().minimumSize(a, mo) != e) { ok = false; cout << "FAIL 1760 brute\n"; }
    }
    cout << (ok ? "OK 1760" : "FAIL 1760") << "\n";
}
