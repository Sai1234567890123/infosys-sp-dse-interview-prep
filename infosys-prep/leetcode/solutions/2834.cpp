// LC 2834 Find the Minimum Possible Sum of a Beautiful Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumPossibleSum(int n, int target) {
        const long long MOD = 1e9 + 7;
        long long m = min<long long>(n, target / 2);    // take 1..m (smaller of each pair a, target-a)
        long long rest = n - m;                          // then target, target+1, ...
        long long sum = m * (m + 1) / 2 % MOD;
        sum += (rest % MOD) * (target % MOD) % MOD;      // rest * target
        sum += (rest * (rest - 1) / 2) % MOD;            // 0 + 1 + ... + (rest-1); fits in 64 bits
        return sum % MOD;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int n, int t, int exp) { int r = Solution().minimumPossibleSum(n, t); if (r != exp) { ok = false; printf("FAIL 2834 %d %d got %d exp %d\n", n, t, r, exp); } };
    chk(2, 3, 4); chk(3, 3, 8); chk(1, 1, 1);
    for (int n = 1; n <= 60; n++) for (int t = 1; t <= 60; t++) {   // brute: greedy set building
        set<int> s; long long sum = 0; for (int x = 1; (int)s.size() < n; x++) if (!s.count(t - x)) { s.insert(x); sum += x; }
        chk(n, t, sum % 1000000007);
    }
    if (ok) puts("OK 2834");
}
