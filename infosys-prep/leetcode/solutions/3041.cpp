// LC 3041 Maximize Consecutive Elements in an Array After Modification
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSelectedElements(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        // dp[v] = longest run of consecutive values ending exactly at v, using elements seen so far
        unordered_map<int, int> dp;
        int ans = 0;
        for (int x : nums) {
            // use x as x+1 first: it extends a run ending at x (built from earlier, smaller elements)
            dp[x + 1] = max(dp[x + 1], (dp.count(x) ? dp[x] : 0) + 1);
            // then use x unchanged: extends a run ending at x-1
            dp[x] = max(dp[x], (dp.count(x - 1) ? dp[x - 1] : 0) + 1);
            ans = max({ans, dp[x], dp[x + 1]});
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<int> a) {
    int n = a.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) {
        set<int> s; for (int i = 0; i < n; i++) s.insert(a[i] + ((m >> i) & 1));
        int run = 0, prev = -5;
        for (int v : s) { run = (v == prev + 1) ? run + 1 : 1; prev = v; best = max(best, run); }
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{2,1,5,1,1}; ok &= Solution().maxSelectedElements(a) == 3; }
    { vector<int> a{1,4,7,10}; ok &= Solution().maxSelectedElements(a) == 1; }
    mt19937 rng(13);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 8;
        vector<int> b = a;
        if (Solution().maxSelectedElements(b) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 3041" : "FAIL 3041") << "\n";
}
