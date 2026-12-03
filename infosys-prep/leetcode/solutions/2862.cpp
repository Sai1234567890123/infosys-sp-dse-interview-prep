// LC 2862 Maximum Element-Sum of a Complete Subset of Indices
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumSum(vector<int>& nums) {
        int n = nums.size();
        long long best = 0;
        // i*j is a perfect square iff i and j share the same square-free part b,
        // i.e. the indices are b*1, b*4, b*9, ... ; try every b and sum that chain (1-indexed)
        for (int b = 1; b <= n; b++) {
            long long sum = 0;
            for (long long j = 1; b * j * j <= n; j++) sum += nums[b * j * j - 1];
            best = max(best, sum);
        }
        return best;
    }
};
// ---- tests ----
long long brute(const vector<int>& a) {
    int n = a.size(); long long best = 0;
    auto isSq = [](long long x) { long long r = llround(sqrt((double)x)); while (r * r > x) r--; while ((r + 1) * (r + 1) <= x) r++; return r * r == x; };
    for (int m = 1; m < (1 << n); m++) {
        bool ok = true; long long s = 0;
        for (int i = 0; i < n && ok; i++) if (m >> i & 1) { s += a[i]; for (int j = i + 1; j < n; j++) if ((m >> j & 1) && !isSq((long long)(i + 1) * (j + 1))) { ok = false; break; } }
        if (ok) best = max(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{8,7,3,5,7,2,4,9}; ok &= Solution().maximumSum(a) == 16; }
    { vector<int> a{8,10,3,8,1,13,7,9,4}; ok &= Solution().maximumSum(a) == 20; }
    mt19937 rng(97);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 13; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 20;
        if (Solution().maximumSum(a) != brute(a)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2862" : "FAIL 2862") << "\n";
}
