// LC 3534 Path Existence Queries in a Graph II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> pathExistenceQueries(int n, vector<int>& nums, int maxDiff, vector<vector<int>>& queries) {
        vector<int> ord(n);
        iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](int a, int b) { return nums[a] < nums[b]; });
        vector<int> pos(n), val(n);                       // pos[node] = index in sorted order
        for (int i = 0; i < n; i++) { pos[ord[i]] = i; val[i] = nums[ord[i]]; }
        const int LOG = 17;
        // up[0][i] = farthest sorted index reachable from i in one edge
        vector<vector<int>> up(LOG + 1, vector<int>(n));
        for (int i = 0, j = 0; i < n; i++) {
            while (j + 1 < n && val[j + 1] - val[i] <= maxDiff) j++;   // two pointers
            j = max(j, i);
            up[0][i] = j;
        }
        for (int k = 1; k <= LOG; k++)                    // up[k][i] = farthest after 2^k greedy jumps
            for (int i = 0; i < n; i++) up[k][i] = up[k - 1][up[k - 1][i]];
        vector<int> ans;
        for (auto& q : queries) {
            int u = q[0], v = q[1];
            if (u == v) { ans.push_back(0); continue; }
            int a = min(pos[u], pos[v]), b = max(pos[u], pos[v]);
            // greedy: always jump as far right as possible; take big jumps that still stop before b
            int steps = 0, cur = a;
            for (int k = LOG; k >= 0; k--)
                if (up[k][cur] < b) { cur = up[k][cur]; steps += 1 << k; }
            ans.push_back(up[0][cur] >= b ? steps + 1 : -1);   // one more jump must reach b
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(int n, vector<int>& nums, int D, vector<vector<int>>& qs) {
    vector<int> r;
    for (auto &q : qs) {
        vector<int> d(n, -1); queue<int> Q; Q.push(q[0]); d[q[0]] = 0;
        while (!Q.empty()) { int u = Q.front(); Q.pop(); for (int v = 0; v < n; v++) if (d[v] < 0 && abs(nums[u] - nums[v]) <= D) { d[v] = d[u] + 1; Q.push(v); } }
        r.push_back(d[q[1]]);
    }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{1,8,3,4,2}; vector<vector<int>> q{{0,3},{2,4}}; ok &= Solution().pathExistenceQueries(5, a, 3, q) == vector<int>({1,1}); }
    { vector<int> a{5,3,1,9,10}; vector<vector<int>> q{{0,1},{0,2},{2,3},{4,3}}; ok &= Solution().pathExistenceQueries(5, a, 2, q) == vector<int>({1,2,-1,1}); }
    { vector<int> a{3,6,1}; vector<vector<int>> q{{0,0},{0,1},{1,2}}; ok &= Solution().pathExistenceQueries(3, a, 1, q) == vector<int>({0,-1,-1}); }
    if (!ok) { cout << "FAIL 3534 examples\n"; return 0; }
    mt19937 rng(131);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 15; vector<int> a(n); for (auto &x : a) x = rng() % 30; int D = rng() % 6;
        int qn = 1 + rng() % 10; vector<vector<int>> q(qn); for (auto &v : q) v = {(int)(rng() % n), (int)(rng() % n)};
        if (Solution().pathExistenceQueries(n, a, D, q) != brute(n, a, D, q)) { cout << "FAIL 3534 brute\n"; return 0; }
    }
    cout << "OK 3534\n";
}
