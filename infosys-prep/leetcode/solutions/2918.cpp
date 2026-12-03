// LC 2918 Minimum Equal Sum of Two Arrays After Replacing Zeros
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minSum(vector<int>& nums1, vector<int>& nums2) {
        long long s1 = 0, s2 = 0; int z1 = 0, z2 = 0;
        for (int x : nums1) { s1 += x; z1 += (x == 0); }
        for (int x : nums2) { s2 += x; z2 += (x == 0); }
        long long lo1 = s1 + z1, lo2 = s2 + z2;      // smallest reachable sums (each zero -> 1)
        if (z1 == 0 && lo2 > s1) return -1;          // nums1 is fixed and too small
        if (z2 == 0 && lo1 > s2) return -1;          // nums2 is fixed and too small
        return max(lo1, lo2);                        // a side with zeros can grow to any larger sum
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, vector<int> b, long long exp) { long long r = Solution().minSum(a, b); if (r != exp) { ok = false; printf("FAIL 2918 got %lld exp %lld\n", r, exp); } };
    chk({3,2,0,1,0}, {6,5,0}, 12); chk({2,0,2,0}, {1,4}, -1);
    mt19937 rng(13);
    for (int t = 0; t < 400; t++) {   // brute: try every target sum
        int n = rng() % 4 + 1, m = rng() % 4 + 1; vector<int> a(n), b(m); for (auto &x : a) x = rng() % 4; for (auto &x : b) x = rng() % 4;
        auto can = [](vector<int> &v, int T) { int s = 0, z = 0; for (int x : v) { s += x; z += !x; } return z ? T >= s + z : T == s; };
        long long ans = -1; for (int T = 0; T <= 40; T++) if (can(a, T) && can(b, T)) { ans = T; break; }
        chk(a, b, ans);
    }
    if (ok) puts("OK 2918");
}
