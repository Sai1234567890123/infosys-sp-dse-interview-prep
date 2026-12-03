// LC 2134 Minimum Swaps to Group All 1's Together II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSwaps(vector<int>& nums) {
        int n = nums.size();
        int ones = accumulate(nums.begin(), nums.end(), 0);   // final block length
        if (ones == 0) return 0;
        int cur = 0;
        for (int i = 0; i < ones; i++) cur += nums[i];       // first window
        int best = cur;
        for (int i = 1; i < n; i++) {                         // window starting at i (circular)
            cur += nums[(i + ones - 1) % n] - nums[i - 1];
            best = max(best, cur);
        }
        return ones - best;                                   // zeros inside the best window must be swapped out
    }
};
// ---- tests ----
int brute(vector<int> v) {   // BFS over swap states, n <= 8
    int n = v.size(), s = 0;
    for (int i = 0; i < n; i++) if (v[i]) s |= 1 << i;
    int ones = __builtin_popcount(s);
    auto good = [&](int m) {
        if (ones == 0) return true;
        for (int st = 0; st < n; st++) {
            int w = 0;
            for (int j = 0; j < ones; j++) w |= 1 << ((st + j) % n);
            if (w == m) return true;
        }
        return false;
    };
    map<int,int> d; queue<int> q; d[s] = 0; q.push(s);
    while (!q.empty()) {
        int m = q.front(); q.pop();
        if (good(m)) return d[m];
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
            if (((m >> i) & 1) == ((m >> j) & 1)) continue;
            int nm = m ^ (1 << i) ^ (1 << j);
            if (!d.count(nm)) { d[nm] = d[m] + 1; q.push(nm); }
        }
    }
    return -1;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {0,1,0,1,1,0,0}, b = {0,1,1,1,0,0,1,1,0}, c = {1,1,0,0,1};
    ok &= sol.minSwaps(a) == 1;
    ok &= sol.minSwaps(b) == 2;
    ok &= sol.minSwaps(c) == 0;
    mt19937 rng(11);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 8 + 1; vector<int> v(n); for (int& x : v) x = rng() % 2;
        if (sol.minSwaps(v) != brute(v)) { ok = false; }
    }
    puts(ok ? "OK 2134" : "FAIL 2134");
}
