// LC 2747 Count Zero Request Servers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> countServers(int n, vector<vector<int>>& logs, int x, vector<int>& queries) {
        sort(logs.begin(), logs.end(), [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
        int q = queries.size();
        vector<int> order(q), ans(q);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return queries[a] < queries[b]; });
        vector<int> cnt(n + 1, 0);       // requests per server inside the current window
        int active = 0, l = 0, r = 0, m = logs.size();
        for (int idx : order) {
            int hiT = queries[idx], loT = hiT - x;
            while (r < m && logs[r][1] <= hiT) { if (cnt[logs[r][0]]++ == 0) active++; r++; }   // enter window
            while (l < r && logs[l][1] < loT) { if (--cnt[logs[l][0]] == 0) active--; l++; }    // leave window
            ans[idx] = n - active;       // servers with no request in [q-x, q]
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> lg{{1,3},{2,6},{1,5}}; vector<int> q{10,11}; ok &= Solution().countServers(3, lg, 5, q) == vector<int>({1,2}); }
    { vector<vector<int>> lg{{2,4},{2,1},{1,2},{3,1}}; vector<int> q{3,4}; ok &= Solution().countServers(3, lg, 2, q) == vector<int>({0,1}); }
    if (!ok) { cout << "FAIL 2747 examples\n"; return 0; }
    mt19937 rng(113);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 6, m = 1 + rng() % 10, x = 1 + rng() % 5, q = 1 + rng() % 6;
        vector<vector<int>> lg(m); for (auto& e : lg) e = {1 + (int)(rng() % n), 1 + (int)(rng() % 20)};
        vector<int> qs(q); for (auto& v : qs) v = x + 1 + rng() % 20;
        vector<int> exp(q);
        for (int j = 0; j < q; j++) { set<int> s; for (auto& e : lg) if (e[1] >= qs[j] - x && e[1] <= qs[j]) s.insert(e[0]); exp[j] = n - s.size(); }
        if (Solution().countServers(n, lg, x, qs) != exp) { cout << "FAIL 2747 brute\n"; return 0; }
    }
    cout << "OK 2747\n";
}
