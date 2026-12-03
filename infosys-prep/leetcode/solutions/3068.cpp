// LC 3068 Find the Maximum Sum of Node Values
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumValueSum(vector<int>& nums, int k, vector<vector<int>>& edges) {
        // Applying the operation along every edge of a path XORs only its two endpoints,
        // so in a tree we can XOR ANY even-sized set of nodes. Edges no longer matter.
        long long sum = 0;
        int flips = 0;
        long long minLoss = LLONG_MAX;              // cheapest way to fix the parity
        for (int x : nums) {
            long long y = x ^ k;
            sum += max<long long>(x, y);
            if (y > x) flips++;
            minLoss = min(minLoss, llabs(y - x));   // cost of switching this node's choice
        }
        // odd number of wanted flips: undo one gain or add one loss, whichever is smaller
        return flips % 2 == 0 ? sum : sum - minLoss;
    }
};
// ---- tests ----
long long brute(vector<int>& a, int k, vector<vector<int>>& edges) {   // BFS over reachable XOR masks via real edge operations
    int n = a.size(); vector<char> seen(1 << n, 0); seen[0] = 1; queue<int> q; q.push(0); long long best = 0;
    while (!q.empty()) {
        int m = q.front(); q.pop();
        long long s = 0; for (int i = 0; i < n; i++) s += (m >> i & 1) ? (a[i] ^ k) : a[i];
        best = max(best, s);
        for (auto& e : edges) { int nm = m ^ (1 << e[0]) ^ (1 << e[1]); if (!seen[nm]) { seen[nm] = 1; q.push(nm); } }
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,1}; vector<vector<int>> e{{0,1},{0,2}}; ok &= Solution().maximumValueSum(a, 3, e) == 6; }
    { vector<int> a{2,3}; vector<vector<int>> e{{0,1}}; ok &= Solution().maximumValueSum(a, 7, e) == 9; }
    { vector<int> a{7,7,7,7,7,7}; vector<vector<int>> e{{0,1},{0,2},{0,3},{0,4},{0,5}}; ok &= Solution().maximumValueSum(a, 3, e) == 42; }
    mt19937 rng(61);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 9; vector<int> a(n); for (auto& x : a) x = rng() % 32; int k = 1 + rng() % 31;
        vector<vector<int>> e; for (int v = 1; v < n; v++) e.push_back({(int)(rng() % v), v});
        if (Solution().maximumValueSum(a, k, e) != brute(a, k, e)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3068" : "FAIL 3068") << "\n";
}
