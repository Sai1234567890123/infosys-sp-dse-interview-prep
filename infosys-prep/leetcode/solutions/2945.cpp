// LC 2945 Find Maximum Non-decreasing Array Length
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMaximumLength(vector<int>& nums) {
        int n = nums.size();
        vector<long long> pre(n + 1, 0), last(n + 1, 0);   // last[i] = smallest possible last block sum for prefix i
        vector<int> dp(n + 1, 0);                          // dp[i] = most blocks for prefix of length i
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];
        // split j is usable for i when pre[i] >= pre[j] + last[j]; take the LARGEST usable j
        // (dp is non-decreasing in j and a later j gives a smaller last block)
        deque<int> q = {0};
        for (int i = 1; i <= n; i++) {
            while (q.size() > 1 && pre[q[1]] + last[q[1]] <= pre[i]) q.pop_front();  // front = largest usable j
            int j = q.front();
            dp[i] = dp[j] + 1;
            last[i] = pre[i] - pre[j];
            long long key = pre[i] + last[i];
            // a newer index with a smaller-or-equal key dominates older ones
            while (!q.empty() && pre[q.back()] + last[q.back()] >= key) q.pop_back();
            q.push_back(i);
        }
        return dp[n];
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size(), best = 0;
    for (int m = 0; m < (1 << (n - 1)); m++) {          // bit k set = cut after position k
        vector<long long> b; long long s = 0;
        for (int i = 0; i < n; i++) { s += a[i]; if (i == n - 1 || (m >> i & 1)) { b.push_back(s); s = 0; } }
        if (is_sorted(b.begin(), b.end())) best = max(best, (int)b.size());
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{5,2,2}; ok &= Solution().findMaximumLength(a) == 1; }
    { vector<int> a{1,2,3,4}; ok &= Solution().findMaximumLength(a) == 4; }
    { vector<int> a{4,3,2,6}; ok &= Solution().findMaximumLength(a) == 3; }
    mt19937 rng(11);
    for (int it = 0; it < 600 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 8;
        if (Solution().findMaximumLength(a) != brute(a)) { ok = false; cout << "FAIL 2945 random\n"; }
    }
    cout << (ok ? "OK 2945" : "FAIL 2945") << endl;
}
