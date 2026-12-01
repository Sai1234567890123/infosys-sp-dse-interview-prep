// LC 973 K Closest Points to Origin
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        auto d = [](const vector<int>& p) { return p[0] * p[0] + p[1] * p[1]; };   // squared distance, no sqrt
        // max-heap of size k on distance: top is the farthest of the current best k
        priority_queue<pair<int,int>> pq;
        for (int i = 0; i < (int)points.size(); i++) {
            pq.push({d(points[i]), i});
            if ((int)pq.size() > k) pq.pop();
        }
        vector<vector<int>> res;
        while (!pq.empty()) { res.push_back(points[pq.top().second]); pq.pop(); }
        return res;
    }
};
// ---- tests ----
bool same(vector<vector<int>> a, vector<vector<int>> b) { sort(a.begin(), a.end()); sort(b.begin(), b.end()); return a == b; }
int main() {
    bool ok = true;
    { vector<vector<int>> p{{1,3},{-2,2}}; if (!same(Solution().kClosest(p, 1), {{-2,2}})) { ok = false; cout << "FAIL 973 ex1\n"; } }
    { vector<vector<int>> p{{3,3},{5,-1},{-2,4}}; if (!same(Solution().kClosest(p, 2), {{3,3},{-2,4}})) { ok = false; cout << "FAIL 973 ex2\n"; } }
    if (ok) cout << "OK 973\n";
}
