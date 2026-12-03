// LC 2916 Subarrays Distinct Element Sum of Squares II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // Fenwick tree supporting range add and range sum (two BITs)
    int n;
    vector<long long> b1, b2;
    void add(vector<long long>& b, int i, long long v) { for (; i <= n; i += i & -i) b[i] += v; }
    long long sum(vector<long long>& b, int i) { long long s = 0; for (; i > 0; i -= i & -i) s += b[i]; return s; }
    void rangeAdd(int l, int r, long long v) { add(b1, l, v); add(b1, r + 1, -v); add(b2, l, v * (l - 1)); add(b2, r + 1, -v * r); }
    long long prefix(int i) { return sum(b1, i) * i - sum(b2, i); }
    long long rangeSum(int l, int r) { return prefix(r) - prefix(l - 1); }
public:
    int sumCounts(vector<int>& nums) {
        const long long MOD = 1e9 + 7;
        n = nums.size(); b1.assign(n + 2, 0); b2.assign(n + 2, 0);
        // cnt[l] = distinct count of nums[l..r] for the current right end r (1-based l)
        // sq = sum over l of cnt[l]^2 for the current r
        unordered_map<int, int> last;           // value -> last 1-based position
        long long sq = 0, ans = 0;
        for (int r = 1; r <= n; r++) {
            int p = last.count(nums[r - 1]) ? last[nums[r - 1]] : 0;
            // nums[r] is new for every start l in (p, r]: cnt[l] += 1 there,
            // and (c+1)^2 = c^2 + 2c + 1 adds 2 * (sum of those c) + (r - p)
            long long s = rangeSum(p + 1, r);
            sq = (sq + 2 * (s % MOD) + (r - p)) % MOD;
            rangeAdd(p + 1, r, 1);
            ans = (ans + sq) % MOD;              // all subarrays ending at r
            last[nums[r - 1]] = r;
        }
        return (int)ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a = {1,2,1}; if (Solution().sumCounts(a) != 15) { ok = false; cout << "FAIL 2916 ex1\n"; } }
    { vector<int> a = {2,2}; if (Solution().sumCounts(a) != 3) { ok = false; cout << "FAIL 2916 ex2\n"; } }
    mt19937 rng(37);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 15 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 5 + 1;
        long long exp = 0; for (int i = 0; i < n; i++) { set<int> s; for (int j = i; j < n; j++) { s.insert(a[j]); exp += (long long)s.size() * s.size(); } }
        if (Solution().sumCounts(a) != exp % 1000000007) { ok = false; cout << "FAIL 2916 brute\n"; }
    }
    { vector<int> a(100000); for (int i = 0; i < 100000; i++) a[i] = i + 1; long long n = 100000, exp = 0;   // all distinct: sum over lengths L of (n-L+1)*L^2
      for (long long L = 1; L <= n; L++) exp = (exp + (n - L + 1) % 1000000007 * (L * L % 1000000007)) % 1000000007;
      if (Solution().sumCounts(a) != exp) { ok = false; cout << "FAIL 2916 big\n"; } }
    if (ok) cout << "OK 2916\n";
}
