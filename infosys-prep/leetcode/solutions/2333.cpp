// LC 2333 Minimum Sum of Squared Difference
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minSumSquareDiff(vector<int>& nums1, vector<int>& nums2, int k1, int k2) {
        int n = nums1.size();
        long long k = (long long)k1 + k2;        // a +-1 on either array shrinks |diff| by 1
        vector<long long> d(n);
        long long total = 0, mx = 0;
        for (int i = 0; i < n; i++) { d[i] = abs(nums1[i] - nums2[i]); total += d[i]; mx = max(mx, d[i]); }
        if (total <= k) return 0;                // every difference can reach 0
        // need(x) = operations to cut every difference down to at most x
        auto need = [&](long long x) { long long s = 0; for (long long v : d) if (v > x) s += v - x; return s; };
        long long lo = 0, hi = mx;               // smallest level x with need(x) <= k
        while (lo < hi) {
            long long mid = (lo + hi) / 2;
            if (need(mid) <= k) hi = mid; else lo = mid + 1;
        }
        long long x = lo, rem = k - need(x);     // rem < number of values now sitting at level x
        long long ans = 0;
        for (long long v : d) {
            if (v >= x) {
                if (rem > 0 && x > 0) { ans += (x - 1) * (x - 1); rem--; }   // spend leftovers one each
                else ans += x * x;
            } else ans += v * v;
        }
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int> a, vector<int> b, int k) {
    int n = a.size();
    const long long INF = LLONG_MAX / 4;
    vector<long long> dp(k + 1, INF); dp[0] = 0;   // dp[j] = best sum using exactly j operations
    for (int i = 0; i < n; i++) {
        long long d = abs(a[i] - b[i]);
        vector<long long> nd(k + 1, INF);
        for (int j = 0; j <= k; j++) if (dp[j] < INF)
            for (int t = 0; j + t <= k; t++) nd[j + t] = min(nd[j + t], dp[j] + (d - t) * (d - t));
        dp = nd;
    }
    return *min_element(dp.begin(), dp.end());
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, vector<int> b, int k1, int k2, long long want, const char* tag) {
        long long r = Solution().minSumSquareDiff(a, b, k1, k2);
        if (r != want) { ok = false; cout << "FAIL 2333 " << tag << " got " << r << " want " << want << "\n"; }
    };
    chk({1,2,3,4}, {2,10,20,19}, 0, 0, 579, "ex1");
    chk({1,4,10,12}, {5,8,6,9}, 1, 1, 43, "ex2");
    mt19937 rng(43);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 6, k1 = rng() % 7, k2 = rng() % 7;
        vector<int> a(n), b(n);
        for (auto& x : a) x = rng() % 10;
        for (auto& x : b) x = rng() % 10;
        chk(a, b, k1, k2, brute(a, b, k1 + k2), "brute");
    }
    chk(vector<int>(100000, 100000), vector<int>(100000, 0), 1000000000, 1000000000, 640000000000000LL, "big levelled");
    chk(vector<int>(100000, 100000), vector<int>(100000, 0), 0, 0, 100000LL * 100000 * 100000, "big");
    cout << (ok ? "OK 2333" : "FAIL 2333") << "\n";
}
