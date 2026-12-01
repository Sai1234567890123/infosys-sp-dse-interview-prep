// LC 2580 Count Ways to Group Overlapping Ranges
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countWays(vector<vector<int>>& ranges) {
        const long long MOD = 1e9 + 7;
        sort(ranges.begin(), ranges.end());          // by start
        long long ans = 1;
        int curEnd = -1;                             // end of the current merged block
        for (auto& r : ranges) {
            if (r[0] > curEnd) ans = ans * 2 % MOD;  // new connected block: 2 choices of group
            curEnd = max(curEnd, r[1]);
        }
        return (int)ans;
    }
};
// ---- tests ----
int brute(vector<vector<int>> r) {
    int n = r.size(), c = 0;
    for (int m = 0; m < (1 << n); m++) {
        bool ok = true;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
            if (max(r[i][0], r[j][0]) <= min(r[i][1], r[j][1]) && ((m >> i & 1) != (m >> j & 1))) ok = false;
        c += ok;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<vector<int>> r{{6,10},{5,15}}; ok &= Solution().countWays(r) == 2; }
    { vector<vector<int>> r{{1,3},{10,20},{2,5},{4,8}}; ok &= Solution().countWays(r) == 4; }
    mt19937 rng(31);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8; vector<vector<int>> r(n);
        for (auto& x : r) { int a = rng() % 20, b = rng() % 20; x = {min(a, b), max(a, b)}; }
        int b = brute(r);
        if (Solution().countWays(r) != b) ok = false;
    }
    cout << (ok ? "OK 2580" : "FAIL 2580") << "\n";
}
