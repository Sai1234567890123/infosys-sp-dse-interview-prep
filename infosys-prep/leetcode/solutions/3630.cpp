// LC 3630 Partition Array for Maximum XOR and AND
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximizeXorAndXor(vector<int>& nums) {
        int n = nums.size(), full = 1 << n;
        // AND and XOR of every subset, built from the subset without its lowest element
        vector<int> andOf(full), xorOf(full);
        andOf[0] = 0; xorOf[0] = 0;                        // AND of an empty B counts as 0
        for (int m = 1; m < full; m++) {
            int low = __builtin_ctz(m), rest = m & (m - 1);
            andOf[m] = rest ? (andOf[rest] & nums[low]) : nums[low];
            xorOf[m] = xorOf[rest] ^ nums[low];
        }
        long long best = 0;
        for (int B = 0; B < full; B++) {
            int other = (full - 1) ^ B;
            int s = xorOf[other];                          // XOR(A) ^ XOR(C) = s is fixed
            // XOR(A) + XOR(C) = x + (s ^ x) = s + 2 * (x & ~s), x = any subset XOR of the others
            // -> maximize (x & ~s): linear basis of the others masked with ~s
            int basis[30] = {0};
            for (int i = 0; i < n; i++) if (other >> i & 1) {
                int v = nums[i] & ~s;
                for (int bit = 29; bit >= 0 && v; bit--) {
                    if (!(v >> bit & 1)) continue;
                    if (!basis[bit]) { basis[bit] = v; break; }
                    v ^= basis[bit];
                }
            }
            int mx = 0;
            for (int bit = 29; bit >= 0; bit--) mx = max(mx, mx ^ basis[bit]);   // greedy max XOR
            best = max(best, (long long)andOf[B] + s + 2LL * mx);
        }
        return best;
    }
};
// ---- tests ----
long long brute(vector<int>& a) {
    int n = a.size(); long long best = 0; int total = 1; for (int i = 0; i < n; i++) total *= 3;
    for (int code = 0; code < total; code++) {
        int c = code; long long xa = 0, xc = 0, nb = 0; long long ab = -1;
        for (int i = 0; i < n; i++, c /= 3) {
            if (c % 3 == 0) xa ^= a[i]; else if (c % 3 == 2) xc ^= a[i]; else { ab = (nb ? (ab & a[i]) : a[i]); nb++; }
        }
        best = max(best, xa + (nb ? ab : 0) + xc);
    }
    return best;
}
int main() {
    bool ok = true;
    auto check = [&](vector<int> a, long long exp, const char* name) {
        long long r = Solution().maximizeXorAndXor(a); if (r != exp) { ok = false; cout << name << " got " << r << " exp " << exp << "\n"; }
    };
    check({2,3}, 5, "ex1");
    check({1,3,2}, 6, "ex2");
    check({2,3,6,7}, 15, "ex3");
    mt19937 rng(3630);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 7, M = rng() % 2 ? 16 : 1000000000; vector<int> a(n); for (auto& x : a) x = 1 + rng() % M;
        check(a, brute(a), "brute");
    }
    {   // timing on the largest size
        vector<int> a(19); for (auto& x : a) x = 1 + rng() % 1000000000;
        auto t0 = chrono::steady_clock::now(); Solution().maximizeXorAndXor(a);
        double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
        if (ms > 2000) { ok = false; cout << "slow " << ms << "ms\n"; }
    }
    cout << (ok ? "OK 3630" : "FAIL 3630") << "\n";
}
