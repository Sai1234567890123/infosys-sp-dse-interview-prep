// LC 1814 Count Nice Pairs in an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countNicePairs(vector<int>& nums) {
        const long long MOD = 1e9 + 7;
        unordered_map<long long, long long> cnt;   // key = x - rev(x)
        long long ans = 0;
        for (int x : nums) {
            long long r = 0;
            for (int y = x; y > 0; y /= 10) r = r * 10 + y % 10;   // rev(x)
            long long key = x - r;
            ans += cnt[key]++;                     // pair with every earlier equal key
        }
        return ans % MOD;
    }
};
// ---- tests ----
long long rv(long long x) { long long r = 0; for (; x; x /= 10) r = r * 10 + x % 10; return r; }
int main() {
    bool ok = true;
    { vector<int> a{42,11,1,97}; ok &= Solution().countNicePairs(a) == 2; }
    { vector<int> a{13,10,35,24,76}; ok &= Solution().countNicePairs(a) == 4; }
    mt19937 rng(2);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto& x : a) x = rng() % 200;
        long long c = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (a[i] + rv(a[j]) == a[j] + rv(a[i])) c++;
        if (Solution().countNicePairs(a) != c) ok = false;
    }
    cout << (ok ? "OK 1814" : "FAIL 1814") << "\n";
}
