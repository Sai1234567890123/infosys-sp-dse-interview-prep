// LC 2967 Minimum Cost to Make Array Equalindromic
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumCost(vector<int>& nums) {
        // all palindromes below 1e9 (about 1.1e5 of them), built from their first half
        vector<int> pals;
        for (int len = 1; len <= 9; len++) {
            int half = (len + 1) / 2, lo = 1;
            for (int i = 1; i < half; i++) lo *= 10;
            for (int h = lo; h < lo * 10; h++) {
                long long p = h; int t = (len % 2) ? h / 10 : h;
                while (t) { p = p * 10 + t % 10; t /= 10; }
                pals.push_back((int)p);
            }
        }                                              // already increasing (by length, then half)
        sort(nums.begin(), nums.end());
        int med = nums[nums.size() / 2];               // sum of |x - y| is smallest at the median
        auto cost = [&](long long y) { long long c = 0; for (int x : nums) c += llabs(x - y); return c; };
        // cost is convex in y, so the best palindrome is the nearest one on either side of the median
        auto it = lower_bound(pals.begin(), pals.end(), med);
        long long best = LLONG_MAX;
        if (it != pals.end()) best = min(best, cost(*it));
        if (it != pals.begin()) best = min(best, cost(*prev(it)));
        return best;
    }
};
// ---- tests ----
bool isPal(int x) { string s = to_string(x); return equal(s.begin(), s.end(), s.rbegin()); }
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4,5}; ok &= Solution().minimumCost(a) == 6; }
    { vector<int> a{10,12,13,14,15}; ok &= Solution().minimumCost(a) == 11; }
    { vector<int> a{22,33,22,33,22}; ok &= Solution().minimumCost(a) == 22; }
    mt19937 rng(107);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 7; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 300;
        long long exp = LLONG_MAX;
        for (int y = 1; y <= 1000; y++) if (isPal(y)) { long long c = 0; for (int x : a) c += abs(x - y); exp = min(exp, c); }
        if (Solution().minimumCost(a) != exp) { ok = false; cout << "mismatch\n"; }
    }
    { vector<int> a{1000000000, 1000000000}; ok &= Solution().minimumCost(a) == 2; }   // nearest is 999999999
    cout << (ok ? "OK 2967" : "FAIL 2967") << "\n";
}
