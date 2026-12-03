// LC 494 Target Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        // P - N = target and P + N = total  ->  P = (total + target) / 2 : count subsets with sum P
        int total = accumulate(nums.begin(), nums.end(), 0);
        if (abs(target) > total || (total + target) % 2) return 0;
        int P = (total + target) / 2;
        vector<int> ways(P + 1, 0);
        ways[0] = 1;
        for (int x : nums)
            for (int s = P; s >= x; s--)   // 0/1 knapsack, downward (zeros double the count, correctly)
                ways[s] += ways[s - x];
        return ways[P];
    }
};
// ---- tests ----
int brute(const vector<int>& a, int t, int i = 0) { if (i == (int)a.size()) return t == 0; return brute(a, t - a[i], i + 1) + brute(a, t + a[i], i + 1); }
int main() {
    bool ok = true;
    { vector<int> a{1,1,1,1,1}; ok &= Solution().findTargetSumWays(a, 3) == 5; }
    { vector<int> a{1}; ok &= Solution().findTargetSumWays(a, 1) == 1; }
    mt19937 rng(494);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = rng() % 6; int t = (int)(rng() % 21) - 10;
        if (Solution().findTargetSumWays(a, t) != brute(a, t)) ok = false;
    }
    cout << (ok ? "OK 494" : "FAIL 494") << "\n";
}
