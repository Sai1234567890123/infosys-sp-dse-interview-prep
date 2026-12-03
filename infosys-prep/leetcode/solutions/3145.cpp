// LC 3145 Find Products of Elements of Big Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // count of set bits and sum of their exponents over all numbers 1..N
    pair<long long, long long> bitsUpTo(long long N) {
        long long cnt = 0, expSum = 0;
        for (int i = 0; i < 50; i++) {
            long long block = 1LL << (i + 1), half = 1LL << i;
            if (half > N) break;
            long long c = (N + 1) / block * half + max(0LL, (N + 1) % block - half);  // numbers in [0,N] with bit i
            cnt += c;
            expSum += c * i;
        }
        return {cnt, expSum};
    }
    // sum of exponents of the first k elements of big_nums (big_nums[0..k-1])
    long long prefixExp(long long k) {
        if (k == 0) return 0;
        long long lo = 0, hi = k;                  // largest N whose powerful arrays fit in k elements
        while (lo < hi) {
            long long mid = lo + (hi - lo + 1) / 2;
            if (bitsUpTo(mid).first <= k) lo = mid; else hi = mid - 1;
        }
        auto [cnt, res] = bitsUpTo(lo);
        long long rest = k - cnt, x = lo + 1;      // take the 'rest' lowest set bits of N+1
        for (int i = 0; rest > 0; i++)
            if (x >> i & 1) { res += i; rest--; }
        return res;
    }
    long long powMod(long long b, long long e, long long m) {
        long long r = 1 % m; b %= m;
        while (e) { if (e & 1) r = r * b % m; b = b * b % m; e >>= 1; }
        return r;
    }
public:
    vector<int> findProductsOfElements(vector<vector<long long>>& queries) {
        vector<int> ans;
        for (auto &q : queries) {
            // every element is a power of two, so the product is 2^(sum of exponents)
            long long e = prefixExp(q[1] + 1) - prefixExp(q[0]);
            ans.push_back((int)powMod(2, e, q[2]));
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<long long>> q{{1,3,7}}; if (Solution().findProductsOfElements(q) != vector<int>{4}) ok = false; }
    { vector<vector<long long>> q{{2,5,3},{7,7,4}}; if (Solution().findProductsOfElements(q) != vector<int>{2,2}) ok = false; }
    vector<long long> big;                         // brute: build big_nums directly
    for (long long x = 1; big.size() < 3000; x++) for (int i = 0; i < 20; i++) if (x >> i & 1) big.push_back(1LL << i);
    mt19937 rng(31);
    for (int it = 0; it < 400 && ok; it++) {
        long long a = rng() % 2500, b = a + rng() % 400; long long m = 1 + rng() % 100000;
        long long p = 1 % m; for (long long i = a; i <= b; i++) p = p * (big[i] % m) % m;
        vector<vector<long long>> q{{a, b, m}};
        if (Solution().findProductsOfElements(q)[0] != p) { ok = false; cout << "mismatch\n"; }
    }
    { vector<vector<long long>> q{{1000000000000000LL, 1000000000000000LL, 100000}, {0, 1000000000000000LL, 99991}};
      auto r = Solution().findProductsOfElements(q); (void)r; }   // runs fast on max input
    cout << (ok ? "OK 3145" : "FAIL 3145") << "\n";
}
