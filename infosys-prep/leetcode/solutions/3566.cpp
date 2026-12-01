// LC 3566 Partition Array into Two Equal Product Subsets
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool checkEqualPartitions(vector<int>& nums, long long target) {
        int n = nums.size();
        // Try every subset as the first group; the rest is the second group.
        for (int mask = 1; mask < (1 << n) - 1; mask++) { // both groups non-empty
            long long a = 1, b = 1;
            bool over = false;
            for (int i = 0; i < n && !over; i++) {
                long long& p = (mask >> i & 1) ? a : b;
                p *= nums[i];
                if (p > target) over = true;  // products only grow (nums >= 1): stop early, avoids overflow
            }
            if (!over && a == target && b == target) return true;
        }
        return false;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<int> a = {3,1,6,8,4}, b = {2,5,3,7};
    if (Solution().checkEqualPartitions(a, 24) != true) { ok = false; cout << "FAIL 3566 ex1\n"; }
    if (Solution().checkEqualPartitions(b, 15) != false) { ok = false; cout << "FAIL 3566 ex2\n"; }
    mt19937 rng(26);
    for (int t = 0; t < 400; t++) { // brute with __int128 full products
        int n = rng() % 6 + 3; set<int> s; while ((int)s.size() < n) s.insert(rng() % 12 + 1); vector<int> v(s.begin(), s.end());
        long long tg = rng() % 200 + 1; if (t % 3 == 0) { __int128 all = 1; for (int x : v) all *= x; long long r = llround(sqrt((double)all)); if ((__int128)r * r == all) tg = r; }
        bool exp = false;
        for (int m = 1; m < (1 << n) - 1; m++) { __int128 p = 1, q = 1; for (int i = 0; i < n; i++) (m >> i & 1 ? p : q) *= v[i]; if (p == tg && q == tg) exp = true; }
        if (Solution().checkEqualPartitions(v, tg) != exp) { ok = false; cout << "FAIL 3566 brute\n"; break; }
    }
    if (ok) cout << "OK 3566\n";
}
