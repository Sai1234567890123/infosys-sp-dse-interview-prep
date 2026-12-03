// LC 3040 Maximum Number of Operations With the Same Score II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> a;
    vector<vector<int>> memo;
    int target;
    // max operations on a[l..r] where every operation must score `target`
    int go(int l, int r) {
        if (r - l + 1 < 2) return 0;
        int& m = memo[l][r];
        if (m != -1) return m;
        int best = 0;
        if (a[l] + a[l + 1] == target) best = max(best, 1 + go(l + 2, r));      // first two
        if (a[r - 1] + a[r] == target) best = max(best, 1 + go(l, r - 2));      // last two
        if (a[l] + a[r] == target)     best = max(best, 1 + go(l + 1, r - 1));  // first and last
        return m = best;
    }
public:
    int maxOperations(vector<int>& nums) {
        a = nums;
        int n = a.size(), ans = 0;
        // the first operation fixes the score, so there are only 3 candidate scores
        for (int t : {a[0] + a[1], a[n - 2] + a[n - 1], a[0] + a[n - 1]}) {
            target = t;
            memo.assign(n, vector<int>(n, -1));
            ans = max(ans, go(0, n - 1));
        }
        return ans;
    }
};
// ---- tests ----
int brute(deque<int> d, int score) {
    if (d.size() < 2) return 0;
    int best = 0, n = d.size();
    auto tryOp = [&](int s, deque<int> e) { if (score == -1 || s == score) best = max(best, 1 + brute(e, s)); };
    { deque<int> e(d.begin() + 2, d.end()); tryOp(d[0] + d[1], e); }
    { deque<int> e(d.begin(), d.end() - 2); tryOp(d[n - 2] + d[n - 1], e); }
    { deque<int> e(d.begin() + 1, d.end() - 1); tryOp(d[0] + d[n - 1], e); }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{3,2,1,2,3,4}; ok &= Solution().maxOperations(a) == 3; }
    { vector<int> a{3,2,6,1,4}; ok &= Solution().maxOperations(a) == 2; }
    mt19937 rng(29);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 9; vector<int> a(n); for (auto& v : a) v = 1 + rng() % 4;
        if (Solution().maxOperations(a) != brute(deque<int>(a.begin(), a.end()), -1)) ok = false;
    }
    { vector<int> a(2000, 1); ok &= Solution().maxOperations(a) == 1000; }
    cout << (ok ? "OK 3040" : "FAIL 3040") << "\n";
}
