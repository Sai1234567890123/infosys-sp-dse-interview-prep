// LC 3618 Split Array by Prime Indices
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long splitArray(vector<int>& nums) {
        int n = nums.size();
        vector<bool> composite(max(n, 2), false);   // sieve of Eratosthenes over indices
        composite[0] = composite[1] = true;
        for (int i = 2; (long long)i * i < n; i++)
            if (!composite[i])
                for (int j = i * i; j < n; j += i) composite[j] = true;
        long long diff = 0;                          // sum(A) - sum(B), long long: up to 1e5 * 1e9
        for (int i = 0; i < n; i++) diff += composite[i] ? -(long long)nums[i] : nums[i];
        return llabs(diff);
    }
};
// ---- tests ----
bool isP(int x) { if (x < 2) return false; for (int d = 2; d * d <= x; d++) if (x % d == 0) return false; return true; }
long long brute(const vector<int>& a) {
    long long A = 0, B = 0; for (int i = 0; i < (int)a.size(); i++) (isP(i) ? A : B) += a[i];
    return llabs(A - B);
}
int main() {
    bool ok = true;
    { vector<int> a{2,3,4}; ok &= Solution().splitArray(a) == 1; }
    { vector<int> a{-1,5,7,0}; ok &= Solution().splitArray(a) == 3; }
    mt19937 rng(23);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 60; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 2000000001LL) - 1000000000;
        if (Solution().splitArray(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 3618" : "FAIL 3618") << "\n";
}
