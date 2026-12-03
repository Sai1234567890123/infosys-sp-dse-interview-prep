// LC 3275 K-th Nearest Obstacle Queries
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> resultsArray(vector<vector<int>>& queries, int k) {
        priority_queue<int> pq;                       // max-heap holding the k smallest distances
        vector<int> res;
        for (auto& q : queries) {
            int d = abs(q[0]) + abs(q[1]);            // at most 2e9, still fits in int
            pq.push(d);
            if ((int)pq.size() > k) pq.pop();         // drop the farthest, keep k nearest
            res.push_back((int)pq.size() == k ? pq.top() : -1);   // top = k-th nearest
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> q{{1,2},{3,4},{2,3},{-3,0}}; ok &= Solution().resultsArray(q, 2) == vector<int>({-1,7,5,3}); }
    { vector<vector<int>> q{{5,5},{4,4},{3,3}}; ok &= Solution().resultsArray(q, 1) == vector<int>({10,8,6}); }
    mt19937 rng(17);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 12, k = 1 + rng() % 5; vector<vector<int>> q(m);
        for (auto& e : q) e = {(int)(rng() % 21) - 10, (int)(rng() % 21) - 10};
        vector<int> exp, ds;
        for (auto& e : q) { ds.push_back(abs(e[0]) + abs(e[1])); auto t = ds; sort(t.begin(), t.end()); exp.push_back((int)t.size() >= k ? t[k-1] : -1); }
        if (Solution().resultsArray(q, k) != exp) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3275" : "FAIL 3275") << "\n";
}
