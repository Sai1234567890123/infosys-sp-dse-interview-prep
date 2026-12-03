// LC 2366 Minimum Replacements to Sort the Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumReplacement(vector<int>& nums) {
        long long ops = 0;
        long long limit = nums.back();               // the last element never needs splitting
        for (int i = (int)nums.size() - 2; i >= 0; i--) {
            long long x = nums[i];
            long long parts = (x + limit - 1) / limit;   // fewest pieces so each piece <= limit
            ops += parts - 1;
            limit = x / parts;                       // split as evenly as possible: smallest piece is floor(x/parts)
        }
        return ops;
    }
};
// ---- tests ----
// brute: memo over (index, limit) trying every piece count, for tiny values
map<pair<int,int>, long long> memo;
long long rec(vector<int>& a, int i, int lim) {
    if (i < 0) return 0;
    auto key = make_pair(i, lim); if (memo.count(key)) return memo[key];
    long long best = LLONG_MAX; int x = a[i];
    for (int p = 1; p <= x; p++) { if ((x + p - 1) / p > lim) continue; best = min(best, p - 1 + rec(a, i - 1, x / p)); }
    return memo[key] = best;
}
int main() {
    bool ok = true;
    vector<int> a = {3,9,3}, b = {1,2,3,4,5};
    if (Solution().minimumReplacement(a) != 2) { ok = false; cout << "FAIL 2366 ex1\n"; }
    if (Solution().minimumReplacement(b) != 0) { ok = false; cout << "FAIL 2366 ex2\n"; }
    mt19937 rng(7);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 6 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 20 + 1;
        memo.clear(); long long exp = rec(v, n - 2, v[n - 1]);
        if (Solution().minimumReplacement(v) != exp) { ok = false; cout << "FAIL 2366 brute\n"; }
    }
    if (ok) cout << "OK 2366\n";
}
