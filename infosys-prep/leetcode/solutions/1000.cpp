// LC 1000 Minimum Cost to Merge Stones
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int mergeStones(vector<int>& stones, int k) {
        int n = stones.size();
        if ((n - 1) % (k - 1) != 0) return -1;          // each merge removes k-1 piles; must end with exactly 1
        vector<int> pre(n + 1, 0);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + stones[i];
        // dp[i][j] = min cost to merge stones[i..j] into as few piles as possible
        // (that is 1 + (len-1) % (k-1) piles)
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int len = 2; len <= n; len++)
            for (int i = 0; i + len - 1 < n; i++) {
                int j = i + len - 1;
                dp[i][j] = INT_MAX;
                // left part [i..mid] becomes exactly one pile, the rest is handled by dp[mid+1][j]
                for (int mid = i; mid < j; mid += k - 1)
                    dp[i][j] = min(dp[i][j], dp[i][mid] + dp[mid + 1][j]);
                if ((len - 1) % (k - 1) == 0) dp[i][j] += pre[j + 1] - pre[i];   // final merge into one pile
            }
        return dp[0][n - 1];
    }
};
// ---- tests ----
map<vector<int>, int> memo;
int brute(const vector<int>& a, int k) { // try every merge of k consecutive piles
    if (a.size() == 1) return 0;
    if ((int)a.size() < k) return -1;
    auto it = memo.find(a); if (it != memo.end()) return it->second;
    int best = -1;
    for (size_t i = 0; i + k <= a.size(); i++) {
        int s = 0; for (int j = 0; j < k; j++) s += a[i + j];
        vector<int> b(a.begin(), a.begin() + i); b.push_back(s); b.insert(b.end(), a.begin() + i + k, a.end());
        int r = brute(b, k); if (r >= 0 && (best < 0 || r + s < best)) best = r + s;
    }
    return memo[a] = best;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{3,2,4,1},{3,2,4,1},{3,5,1,2,6}}; vector<int> ks = {2,3,3}, out = {20,-1,25};
    for (int i = 0; i < 3; i++) if (Solution().mergeStones(in[i], ks[i]) != out[i]) { ok = false; cout << "FAIL 1000 ex" << i + 1 << "\n"; }
    mt19937 rng(14);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 7 + 1, k = rng() % 3 + 2; vector<int> a(n); for (auto& x : a) x = rng() % 9 + 1;
        memo.clear();
        if (Solution().mergeStones(a, k) != brute(a, k)) { ok = false; cout << "FAIL 1000 brute\n"; }
    }
    if (ok) cout << "OK 1000\n";
}
