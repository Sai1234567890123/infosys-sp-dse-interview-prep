// LC 1851 Minimum Interval to Include Each Query
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> minInterval(vector<vector<int>>& intervals, vector<int>& queries) {
        sort(intervals.begin(), intervals.end());            // by left end
        int q = queries.size();
        vector<int> order(q), ans(q, -1);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return queries[a] < queries[b]; });
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;  // (size, right)
        size_t i = 0;
        for (int idx : order) {
            int x = queries[idx];
            while (i < intervals.size() && intervals[i][0] <= x) {          // add intervals that started
                pq.push({intervals[i][1] - intervals[i][0] + 1, intervals[i][1]});
                i++;
            }
            while (!pq.empty() && pq.top().second < x) pq.pop();           // ended before x: useless forever
            if (!pq.empty()) ans[idx] = pq.top().first;
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> iv{{1,4},{2,4},{3,6},{4,4}}; vector<int> qs{2,3,4,5};
      ok &= Solution().minInterval(iv, qs) == vector<int>({3,3,1,4}); }
    { vector<vector<int>> iv{{2,3},{2,5},{1,8},{20,25}}; vector<int> qs{2,19,5,22};
      ok &= Solution().minInterval(iv, qs) == vector<int>({2,-1,4,6}); }
    if (!ok) { cout << "FAIL 1851 examples\n"; return 0; }
    mt19937 rng(5);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 8, q = 1 + rng() % 8;
        vector<vector<int>> iv(n); vector<int> qs(q);
        for (auto &v : iv) { int l = 1 + rng() % 20, r = l + rng() % 8; v = {l, r}; }
        for (auto &x : qs) x = 1 + rng() % 30;
        vector<int> exp(q, -1);
        for (int j = 0; j < q; j++) for (auto &v : iv) if (v[0] <= qs[j] && qs[j] <= v[1]) {
            int s = v[1] - v[0] + 1; if (exp[j] == -1 || s < exp[j]) exp[j] = s; }
        if (Solution().minInterval(iv, qs) != exp) { cout << "FAIL 1851 brute\n"; return 0; }
    }
    cout << "OK 1851\n";
}
