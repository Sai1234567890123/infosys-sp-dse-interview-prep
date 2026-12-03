// LC 2616 Minimize the Maximum Difference of Pairs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimizeMax(vector<int>& nums, int p) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        // can we form p pairs with every difference <= d?
        auto ok = [&](int d) {
            int cnt = 0;
            for (int i = 0; i + 1 < n && cnt < p; ) {
                if (nums[i + 1] - nums[i] <= d) { cnt++; i += 2; } // greedily pair neighbours
                else i++;
            }
            return cnt >= p;
        };
        int lo = 0, hi = nums.back() - nums[0];
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (ok(mid)) hi = mid; else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
int brute(vector<int> a, int p) {
    int n = a.size(), best = INT_MAX;
    // try all ways: recursive choose pairs among unused
    function<void(int,int,int,int)> go = [&](int mask, int start, int left, int cur) {
        if (left == 0) { best = min(best, cur); return; }
        for (int i = start; i < n; i++) if (!(mask >> i & 1))
            for (int j = i + 1; j < n; j++) if (!(mask >> j & 1))
                go(mask | 1 << i | 1 << j, i + 1, left - 1, max(cur, abs(a[i] - a[j])));
    };
    go(0, 0, p, 0);
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{10,1,2,7,1,3}; if (Solution().minimizeMax(a, 2) != 1) { ok = false; cout << "FAIL 2616 ex1\n"; } }
    { vector<int> a{4,2,1,2}; if (Solution().minimizeMax(a, 1) != 0) { ok = false; cout << "FAIL 2616 ex2\n"; } }
    mt19937 rng(1);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 8 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 20;
        int p = rng() % (n / 2 + 1);
        vector<int> b = a;
        if (Solution().minimizeMax(b, p) != brute(a, p)) { ok = false; cout << "FAIL 2616 brute\n"; break; }
    }
    if (ok) cout << "OK 2616\n";
}
