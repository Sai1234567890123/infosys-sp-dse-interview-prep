// LC 1130 Minimum Cost Tree From Leaf Values
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int mctFromLeafValues(vector<int>& arr) {
        // Greedy with a decreasing stack: a small leaf should be merged as early as possible
        // with its smaller neighbour, costing small * min(left bigger, right bigger).
        vector<int> st = {INT_MAX};
        int ans = 0;
        for (int x : arr) {
            while (st.back() <= x) {
                int mid = st.back(); st.pop_back();
                ans += mid * min(st.back(), x);        // merge mid with the cheaper neighbour
            }
            st.push_back(x);
        }
        for (size_t i = 2; i < st.size(); i++) ans += st[i] * st[i - 1]; // remaining decreasing values
        return ans;
    }
};
// ---- tests ----
int brute(vector<int>& a) {   // interval DP
    int n = a.size(); vector<vector<int>> dp(n, vector<int>(n, 0)), mx(n, vector<int>(n));
    for (int i = 0; i < n; i++) { mx[i][i] = a[i]; for (int j = i+1; j < n; j++) mx[i][j] = max(mx[i][j-1], a[j]); }
    for (int len = 2; len <= n; len++) for (int i = 0; i + len - 1 < n; i++) {
        int j = i + len - 1; dp[i][j] = INT_MAX;
        for (int k = i; k < j; k++) dp[i][j] = min(dp[i][j], dp[i][k] + dp[k+1][j] + mx[i][k] * mx[k+1][j]);
    }
    return dp[0][n-1];
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int e) { if (Solution().mctFromLeafValues(a) != e) ok = false, cout << "FAIL 1130 ex\n"; };
    chk({6,2,4}, 32); chk({4,11}, 44);
    mt19937 rng(15);
    for (int t = 0; t < 400; t++) {
        int n = rng()%9+2; vector<int> a(n); for (auto& x : a) x = rng()%15+1;
        if (Solution().mctFromLeafValues(a) != brute(a)) { ok = false; cout << "FAIL 1130 brute\n"; break; }
    }
    if (ok) cout << "OK 1130\n";
}
