// LC 3533 Concatenated Divisibility
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> concatenatedDivisibility(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());              // try smaller numbers first -> lexicographic order
        int n = nums.size(), full = (1 << n) - 1;
        vector<int> mul(n);                           // 10^(digits of nums[i]) mod k
        for (int i = 0; i < n; i++) {
            int p = 1;
            for (int x = nums[i]; x > 0; x /= 10) p = p * 10 % k;
            mul[i] = p;
        }
        // can[mask][r]: having used mask with current remainder r, the rest can be appended to reach 0
        vector<vector<char>> can(1 << n, vector<char>(k, 0));
        can[full][0] = 1;
        for (int mask = full - 1; mask >= 0; mask--)
            for (int r = 0; r < k; r++)
                for (int i = 0; i < n && !can[mask][r]; i++)
                    if (!(mask >> i & 1) && can[mask | 1 << i][(r * mul[i] + nums[i]) % k]) can[mask][r] = 1;
        if (!can[0][0]) return {};
        vector<int> res;
        int mask = 0, r = 0;
        while (mask != full)                          // greedily pick the smallest number that keeps a solution
            for (int i = 0; i < n; i++) {
                if (mask >> i & 1) continue;
                int nr = (r * mul[i] + nums[i]) % k;
                if (can[mask | 1 << i][nr]) { res.push_back(nums[i]); mask |= 1 << i; r = nr; break; }
            }
        return res;
    }
};
// ---- tests ----
vector<int> brute(vector<int> v, int k) {
    sort(v.begin(), v.end());
    do {
        long long r = 0;
        for (int x : v) { string s = to_string(x); for (char c : s) r = (r * 10 + c - '0') % k; }
        if (r == 0) return v;
    } while (next_permutation(v.begin(), v.end()));
    return {};
}
int main() {
    bool good = true;
    auto check = [&](vector<int> v, int k, vector<int> exp) {
        auto got = Solution().concatenatedDivisibility(v, k);
        if (got != exp) { good = false; printf("FAIL 3533 (k=%d)\n", k); }
    };
    check({3,12,45}, 5, {3,12,45});
    check({10,5}, 10, {5,10});
    check({1,2,3}, 5, {});
    mt19937 rng(48);
    for (int t = 0; t < 400 && good; t++) {
        int n = 1 + rng() % 6, k = 1 + rng() % 30;
        vector<int> v(n);
        for (auto& x : v) x = 1 + rng() % (rng() % 2 ? 9 : 300);
        check(v, k, brute(v, k));
    }
    if (good) puts("OK 3533");
}
