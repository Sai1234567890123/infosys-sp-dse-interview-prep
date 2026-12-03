// LC 2070 Most Beautiful Item for Each Query
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> maximumBeauty(vector<vector<int>>& items, vector<int>& queries) {
        sort(items.begin(), items.end());                 // by price
        int k = items.size();
        vector<int> price(k), best(k);                    // best[i] = max beauty among items[0..i]
        for (int i = 0; i < k; i++) {
            price[i] = items[i][0];
            best[i] = max(items[i][1], i ? best[i - 1] : 0);
        }
        vector<int> ans;
        for (int q : queries) {
            int idx = upper_bound(price.begin(), price.end(), q) - price.begin();  // items with price <= q are [0, idx)
            ans.push_back(idx == 0 ? 0 : best[idx - 1]);
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(const vector<vector<int>>& items, const vector<int>& qs) {
    vector<int> r;
    for (int q : qs) { int b = 0; for (auto& it : items) if (it[0] <= q) b = max(b, it[1]); r.push_back(b); }
    return r;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> items, vector<int> qs, vector<int> exp) {
        vector<int> got = Solution().maximumBeauty(items, qs);
        if (got != exp) { ok = false; cout << "FAIL 2070\n"; }
    };
    chk({{1,2},{3,2},{2,4},{5,6},{3,5}}, {1,2,3,4,5,6}, {2,4,5,5,6,6});
    chk({{1,2},{1,2},{1,3},{1,4}}, {1}, {4});
    chk({{10,1000}}, {5}, {0});
    mt19937 rng(61);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 8, m = 1 + rng() % 8;
        vector<vector<int>> items(n); for (auto& x : items) x = {1 + (int)(rng() % 10), 1 + (int)(rng() % 10)};
        vector<int> qs(m); for (auto& q : qs) q = 1 + rng() % 12;
        chk(items, qs, brute(items, qs));
    }
    cout << (ok ? "OK 2070" : "FAIL 2070") << "\n";
}
