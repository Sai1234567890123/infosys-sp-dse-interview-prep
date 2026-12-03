// LC 2818 Apply Operations to Maximize Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const long long MOD = 1'000'000'007;
    long long power(long long b, long long e) {
        long long r = 1; b %= MOD;
        while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
        return r;
    }
public:
    int maximumScore(vector<int>& nums, int k) {
        int n = nums.size(), mx = *max_element(nums.begin(), nums.end());
        vector<int> ps(mx + 1, 0);                      // ps[x] = number of distinct primes of x
        for (int p = 2; p <= mx; p++)
            if (ps[p] == 0) for (int q = p; q <= mx; q += p) ps[q]++;
        // nums[i] is chosen for subarrays [l..r] with l in (L, i], r in [i, R):
        // L = previous index with prime score >= ours (ties go to the left one), R = next with > ours
        vector<int> L(n, -1), R(n, n), st;
        for (int i = 0; i < n; i++) {
            while (!st.empty() && ps[nums[st.back()]] < ps[nums[i]]) { R[st.back()] = i; st.pop_back(); }
            L[i] = st.empty() ? -1 : st.back();
            st.push_back(i);
        }
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return nums[a] > nums[b]; });
        long long ans = 1, left = k;
        for (int i : idx) {                             // greedily use the biggest values first
            if (left == 0) break;
            long long cnt = (long long)(i - L[i]) * (R[i] - i);
            long long t = min(cnt, left);
            ans = ans * power(nums[i], t) % MOD;
            left -= t;
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<int> nums, int k) {
    int n = nums.size();
    auto pscore = [](int x) { int c = 0; for (int p = 2; p * p <= x; p++) if (x % p == 0) { c++; while (x % p == 0) x /= p; } if (x > 1) c++; return c; };
    vector<long long> vals;
    for (int l = 0; l < n; l++) for (int r = l; r < n; r++) {
        int b = l;
        for (int i = l; i <= r; i++) if (pscore(nums[i]) > pscore(nums[b])) b = i;
        vals.push_back(nums[b]);
    }
    sort(vals.rbegin(), vals.rend());
    long long a = 1;
    for (int i = 0; i < k; i++) a = a * vals[i] % 1000000007;
    return a;
}
int main() {
    bool good = true;
    auto check = [&](vector<int> v, int k, int exp) {
        int got = Solution().maximumScore(v, k);
        if (got != exp) { good = false; printf("FAIL 2818 got %d exp %d\n", got, exp); }
    };
    check({8,3,9,3,8}, 2, 81);
    check({19,12,14,6,10,18}, 3, 4788);
    mt19937 rng(48);
    for (int t = 0; t < 400 && good; t++) {
        int n = 1 + rng() % 8; vector<int> v(n);
        for (auto& x : v) x = 1 + rng() % 60;
        int k = 1 + rng() % (n * (n + 1) / 2);
        check(v, k, brute(v, k));
    }
    if (good) puts("OK 2818");
}
