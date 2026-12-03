// LC 2183 Count Array Pairs Divisible by K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countPairs(vector<int>& nums, int k) {
        // only gcd(x, k) matters: k | x*y  <=>  k | gcd(x,k) * gcd(y,k)
        unordered_map<int, long long> cnt;            // gcd value (a divisor of k) -> how many seen so far
        long long ans = 0;
        for (int x : nums) {
            long long g = gcd(x, k);
            for (auto& [d, c] : cnt)                   // at most ~128 divisors of k
                if (g * d % k == 0) ans += c;
            cnt[g]++;
        }
        return ans;
    }
};
// ---- tests ----
long long brute(const vector<int>& a, int k) {
    long long c = 0; for (size_t i = 0; i < a.size(); i++) for (size_t j = i + 1; j < a.size(); j++) if ((long long)a[i] * a[j] % k == 0) c++;
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4,5}; ok &= Solution().countPairs(a, 2) == 7; }
    { vector<int> a{1,2,3,4}; ok &= Solution().countPairs(a, 5) == 0; }
    mt19937 rng(17);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 30, k = 1 + rng() % 60; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 100;
        if (Solution().countPairs(a, k) != brute(a, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2183" : "FAIL 2183") << "\n";
}
