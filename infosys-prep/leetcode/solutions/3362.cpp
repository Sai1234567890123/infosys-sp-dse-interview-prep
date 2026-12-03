// LC 3362 Zero Array Transformation III
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxRemoval(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size(), q = queries.size();
        sort(queries.begin(), queries.end());        // by left end
        priority_queue<int> avail;                   // right ends of queries that start at or before i
        vector<int> endAt(n + 1, 0);                 // difference array of chosen queries
        int active = 0, used = 0;                    // active = chosen queries covering index i
        for (int i = 0, j = 0; i < n; i++) {
            active -= endAt[i];
            while (j < q && queries[j][0] <= i) avail.push(queries[j++][1]);
            while (active < nums[i]) {               // need more coverage: take the query reaching farthest
                if (avail.empty() || avail.top() < i) return -1;
                int r = avail.top(); avail.pop();
                active++; used++; endAt[r + 1]++;
            }
        }
        return q - used;                             // everything not chosen can be removed
    }
};
// ---- tests ----
int brute(const vector<int>& nums, const vector<vector<int>>& qs) {
    int q = qs.size(), n = nums.size(), best = -1;
    for (int mask = 0; mask < (1 << q); mask++) {    // mask = kept queries
        vector<int> cov(n, 0);
        for (int i = 0; i < q; i++) if (mask >> i & 1) for (int x = qs[i][0]; x <= qs[i][1]; x++) cov[x]++;
        bool okm = true; for (int x = 0; x < n; x++) if (cov[x] < nums[x]) okm = false;
        if (okm) best = max(best, q - __builtin_popcount(mask));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{2,0,2}; vector<vector<int>> qs{{0,2},{0,2},{1,1}}; ok &= Solution().maxRemoval(a, qs) == 1; }
    { vector<int> a{1,1,1,1}; vector<vector<int>> qs{{1,3},{0,2},{1,3},{1,2}}; ok &= Solution().maxRemoval(a, qs) == 2; }
    { vector<int> a{1,2,3,4}; vector<vector<int>> qs{{0,3}}; ok &= Solution().maxRemoval(a, qs) == -1; }
    if (!ok) { cout << "FAIL 3362 examples\n"; return 0; }
    mt19937 rng(41);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 6, q = 1 + rng() % 8; vector<int> a(n); for (auto& x : a) x = rng() % 3;
        vector<vector<int>> qs(q); for (auto& v : qs) { int l = rng() % n, r = rng() % n; if (l > r) swap(l, r); v = {l, r}; }
        int exp = brute(a, qs);
        if (Solution().maxRemoval(a, qs) != exp) { cout << "FAIL 3362 brute\n"; return 0; }
    }
    cout << "OK 3362\n";
}
