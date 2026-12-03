// LC 2940 Find Building Where Alice and Bob Can Meet
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> leftmostBuildingQueries(vector<int>& heights, vector<vector<int>>& queries) {
        int n = heights.size(), q = queries.size();
        vector<int> ans(q, -1);
        vector<vector<pair<int, int>>> at(n);      // at[b] = (needed height, query id) to search right of b
        for (int i = 0; i < q; i++) {
            int a = queries[i][0], b = queries[i][1];
            if (a > b) swap(a, b);
            if (a == b || heights[a] < heights[b]) ans[i] = b;   // Alice walks to Bob (or same building)
            else at[b].push_back({heights[a], i});               // need first j > b with h[j] > h[a]
        }
        // st (bottom -> top): indices decreasing, heights strictly decreasing; holds the
        // "visible from the left" buildings of the suffix to the right of the current position
        vector<int> st;
        for (int i = n - 1; i >= 0; i--) {
            for (auto [need, id] : at[i]) {
                // last stack position whose height > need = leftmost building taller than need
                int lo = 0, hi = (int)st.size() - 1, pos = -1;
                while (lo <= hi) {
                    int mid = (lo + hi) / 2;
                    if (heights[st[mid]] > need) { pos = mid; lo = mid + 1; } else hi = mid - 1;
                }
                ans[id] = pos == -1 ? -1 : st[pos];
            }
            while (!st.empty() && heights[st.back()] <= heights[i]) st.pop_back();
            st.push_back(i);
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(const vector<int>& h, const vector<vector<int>>& qs) {
    vector<int> r;
    for (auto &q : qs) {
        int a = q[0], b = q[1], res = -1;
        for (int j = 0; j < (int)h.size(); j++) {
            bool A = (j == a) || (a < j && h[a] < h[j]);
            bool B = (j == b) || (b < j && h[b] < h[j]);
            if (A && B) { res = j; break; }
        }
        r.push_back(res);
    }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> h{6,4,8,5,2,7}; vector<vector<int>> q{{0,1},{0,3},{2,4},{3,4},{2,2}}; if (Solution().leftmostBuildingQueries(h, q) != vector<int>{2,5,-1,5,2}) ok = false; }
    { vector<int> h{5,3,8,2,6,1,4,6}; vector<vector<int>> q{{0,7},{3,5},{5,2},{3,0},{1,6}}; if (Solution().leftmostBuildingQueries(h, q) != vector<int>{7,6,-1,4,6}) ok = false; }
    mt19937 rng(149);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> h(n); for (auto &x : h) x = 1 + rng() % 6;
        vector<vector<int>> q(1 + rng() % 10); for (auto &x : q) x = {(int)(rng() % n), (int)(rng() % n)};
        if (brute(h, q) != Solution().leftmostBuildingQueries(h, q)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2940" : "FAIL 2940") << "\n";
}
