// LC 982 Triples with Bitwise AND Equal To Zero
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countTriplets(vector<int>& nums) {
        // step 1: how many ordered pairs (i, j) give each value nums[i] & nums[j]  (n^2 <= 10^6)
        vector<int> pairCnt(1 << 16, 0);
        for (int a : nums) for (int b : nums) pairCnt[a & b]++;
        // step 2: for each z, we need pair values m with m & z == 0, i.e. m is a submask of ~z
        int ans = 0;
        for (int z : nums) {
            int comp = ~z & 0xFFFF;
            for (int m = comp; ; m = (m - 1) & comp) {  // enumerate all submasks of comp
                ans += pairCnt[m];
                if (m == 0) break;
            }
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<int>& a) { int r = 0; for (int x : a) for (int y : a) for (int z : a) r += (x & y & z) == 0; return r; }
int main() {
    bool ok = true;
    {
        vector<int> a = {2,1,3}; if (Solution().countTriplets(a) != 12) { ok = false; cout << "FAIL 982 ex1\n"; }
    }
    {
        vector<int> a = {0,0,0}; if (Solution().countTriplets(a) != 27) { ok = false; cout << "FAIL 982 ex2\n"; }
    }
    mt19937 rng(35);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 20 + 1; vector<int> a(n); int bits = rng() % 16 + 1; for (auto& x : a) x = rng() % (1 << bits);
        if (Solution().countTriplets(a) != brute(a)) { ok = false; cout << "FAIL 982 brute\n"; }
    }
    {   // timing at the limit
        vector<int> a(1000); for (auto& x : a) x = rng() % 16;   // small values -> large complements
        auto t0 = chrono::steady_clock::now(); int r = Solution().countTriplets(a);
        double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
        if (ms > 2000 || r < 0) { ok = false; cout << "FAIL 982 slow\n"; }
    }
    if (ok) cout << "OK 982\n";
}
