// LC 1482 Minimum Number of Days to Make m Bouquets
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minDays(vector<int>& bloomDay, int m, int k) {
        int n = bloomDay.size();
        if ((long long)m * k > n) return -1;    // not enough flowers at all (m*k can overflow int)
        auto bouquets = [&](int day) {          // greedy: cut a bouquet as soon as k in a row have bloomed
            int run = 0, cnt = 0;
            for (int d : bloomDay) {
                if (d <= day) { if (++run == k) { cnt++; run = 0; } }
                else run = 0;
            }
            return cnt;
        };
        int lo = *min_element(bloomDay.begin(), bloomDay.end()), hi = *max_element(bloomDay.begin(), bloomDay.end());
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (bouquets(mid) >= m) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,10,3,10,2}; ok &= Solution().minDays(a, 3, 1) == 3; }
    { vector<int> a{1,10,3,10,2}; ok &= Solution().minDays(a, 3, 2) == -1; }
    { vector<int> a{7,7,7,7,12,7,7}; ok &= Solution().minDays(a, 2, 3) == 12; }
    mt19937 rng(1482);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8, m = 1 + rng() % 4, k = 1 + rng() % n; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 10;
        int e = -1;
        for (int day = 1; day <= 10 && e == -1; day++) {
            // brute: DP for the max number of disjoint windows of k bloomed flowers
            vector<int> f(n + 1, 0);
            for (int i = 1; i <= n; i++) {
                f[i] = f[i - 1];
                if (i >= k) { bool all = true; for (int j = i - k; j < i; j++) all &= a[j] <= day; if (all) f[i] = max(f[i], f[i - k] + 1); }
            }
            if (f[n] >= m) e = day;
        }
        if (Solution().minDays(a, m, k) != e) { ok = false; cout << "FAIL 1482 brute\n"; }
    }
    cout << (ok ? "OK 1482" : "FAIL 1482") << "\n";
}
