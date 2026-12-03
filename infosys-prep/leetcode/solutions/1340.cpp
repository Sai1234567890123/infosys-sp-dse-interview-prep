// LC 1340 Jump Game V
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> memo;   // memo[i] = most indices visitable starting at i (0 = not computed)
    int dfs(const vector<int>& arr, int d, int i) {
        if (memo[i]) return memo[i];
        int n = arr.size(), best = 1;
        for (int dir : {-1, 1}) {
            for (int step = 1; step <= d; step++) {
                int j = i + dir * step;
                if (j < 0 || j >= n || arr[j] >= arr[i]) break;   // a bar >= arr[i] blocks everything beyond it
                best = max(best, 1 + dfs(arr, d, j));
            }
        }
        return memo[i] = best;
    }
public:
    int maxJumps(vector<int>& arr, int d) {
        int n = arr.size(), ans = 0;
        memo.assign(n, 0);
        // jumps always go to strictly lower bars, so the graph is a DAG and memoisation is safe
        for (int i = 0; i < n; i++) ans = max(ans, dfs(arr, d, i));
        return ans;
    }
};
// ---- tests ----
int bruteFrom(const vector<int>& a, int d, int i) {   // explore every path (no memo)
    int best = 1, n = a.size();
    for (int j = max(0, i - d); j <= min(n - 1, i + d); j++) {
        if (j == i || a[j] >= a[i]) continue;
        bool clear = true; for (int k = min(i, j) + 1; k < max(i, j); k++) if (a[k] >= a[i]) clear = false;
        if (clear) best = max(best, 1 + bruteFrom(a, d, j));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{6,4,14,6,8,13,9,7,10,6,12}; ok &= Solution().maxJumps(a, 2) == 4; }
    { vector<int> a{3,3,3,3,3}; ok &= Solution().maxJumps(a, 3) == 1; }
    { vector<int> a{7,6,5,4,3,2,1}; ok &= Solution().maxJumps(a, 1) == 7; }
    mt19937 rng(71);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 9, d = 1 + rng() % n; vector<int> a(n); for (auto& v : a) v = 1 + rng() % 6;
        int want = 0; for (int i = 0; i < n; i++) want = max(want, bruteFrom(a, d, i));
        if (Solution().maxJumps(a, d) != want) ok = false;
    }
    cout << (ok ? "OK 1340" : "FAIL 1340") << "\n";
}
