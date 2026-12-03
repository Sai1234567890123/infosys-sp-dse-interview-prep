// LC 3326 Minimum Division Operations to Make Array Non Decreasing
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const vector<int>& spf() {                  // smallest prime factor sieve up to 1e6, built once
        static vector<int> s = [] {
            const int N = 1000000;
            vector<int> v(N + 1, 0);
            for (int i = 2; i <= N; i++)
                if (v[i] == 0)
                    for (int j = i; j <= N; j += i)
                        if (v[j] == 0) v[j] = i;
            return v;
        }();
        return s;
    }
public:
    int minOperations(vector<int>& nums) {
        const vector<int>& sp = spf();
        int ops = 0;
        for (int i = (int)nums.size() - 2; i >= 0; i--) {  // the last element should stay as large as possible
            if (nums[i] <= nums[i + 1]) continue;          // already fine, keep it big
            // x / (greatest proper divisor) = smallest prime factor; for a prime it changes nothing
            int p = sp[nums[i]];
            if (p == nums[i] || p > nums[i + 1]) return -1;
            nums[i] = p;
            ops++;
        }
        return ops;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size(), best = INT_MAX;
    auto small = [](int x) { for (int d = 2; d * d <= x; d++) if (x % d == 0) return d; return x; };
    for (int m = 0; m < (1 << n); m++) {
        vector<int> b = a; int cnt = 0; bool okm = true;
        for (int i = 0; i < n; i++) if (m >> i & 1) {
            if (b[i] == 1) { okm = false; break; }          // 1 has no proper divisor
            int s = small(b[i]); if (s == b[i]) { okm = false; break; }  // useless op on a prime
            b[i] = s; cnt++;
        }
        if (okm && is_sorted(b.begin(), b.end())) best = min(best, cnt);
    }
    return best == INT_MAX ? -1 : best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int exp) {
        int got = Solution().minOperations(a);
        if (got != exp) { ok = false; cout << "FAIL 3326 got " << got << " exp " << exp << "\n"; }
    };
    chk({25,7}, 1); chk({7,7,6}, -1); chk({1,1,1,1}, 0);
    mt19937 rng(43);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 8; vector<int> a(n);
        for (auto& x : a) x = 1 + rng() % 40;
        chk(a, brute(a));
    }
    cout << (ok ? "OK 3326" : "FAIL 3326") << "\n";
}
