// LC 1975 Maximum Matrix Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxMatrixSum(vector<vector<int>>& matrix) {
        long long sumAbs = 0;
        int negatives = 0, minAbs = INT_MAX;
        for (auto& row : matrix)
            for (int x : row) {
                sumAbs += abs(x);
                if (x < 0) negatives++;
                minAbs = min(minAbs, abs(x));
            }
        // flips can move a minus sign anywhere and cancel pairs; parity of minus signs never changes
        if (negatives % 2 == 1) sumAbs -= 2LL * minAbs;   // one minus must stay: put it on the smallest |x|
        return sumAbs;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> m{{1,-1},{-1,1}}; ok &= Solution().maxMatrixSum(m) == 4; }
    { vector<vector<int>> m{{1,2,3},{-1,-2,-3},{1,2,3}}; ok &= Solution().maxMatrixSum(m) == 16; }
    mt19937 rng(43);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 2; vector<vector<int>> m(n, vector<int>(n));
        for (auto& r : m) for (auto& x : r) x = (int)(rng() % 11) - 5;
        // brute: BFS over sign masks reachable by flipping adjacent pairs
        int cells = n * n; vector<char> seen(1 << cells, 0); queue<int> q; q.push(0); seen[0] = 1; long long want = LLONG_MIN;
        while (!q.empty()) {
            int s = q.front(); q.pop(); long long sum = 0;
            for (int c = 0; c < cells; c++) sum += (s >> c & 1) ? -m[c / n][c % n] : m[c / n][c % n];
            want = max(want, sum);
            for (int c = 0; c < cells; c++) {
                int r = c / n, col = c % n;
                if (col + 1 < n) { int t = s ^ (1 << c) ^ (1 << (c + 1)); if (!seen[t]) { seen[t] = 1; q.push(t); } }
                if (r + 1 < n) { int t = s ^ (1 << c) ^ (1 << (c + n)); if (!seen[t]) { seen[t] = 1; q.push(t); } }
            }
        }
        if (Solution().maxMatrixSum(m) != want) ok = false;
    }
    cout << (ok ? "OK 1975" : "FAIL 1975") << "\n";
}
