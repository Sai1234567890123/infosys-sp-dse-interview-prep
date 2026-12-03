// LC 2382 Maximum Segment Sum After Removals
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    vector<long long> sum;
    int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }
public:
    vector<long long> maximumSegmentSum(vector<int>& nums, vector<int>& removeQueries) {
        int n = nums.size();
        par.assign(n, -1); sum.assign(n, 0);     // par = -1 means "not added back yet"
        vector<long long> ans(n, 0);
        long long best = 0;
        // Run time backwards: instead of removing, add elements back and merge segments (DSU)
        for (int i = n - 1; i > 0; i--) {
            int x = removeQueries[i];
            par[x] = x; sum[x] = nums[x];
            for (int y : {x - 1, x + 1})
                if (y >= 0 && y < n && par[y] != -1) {          // neighbour already present: merge
                    int ry = find(y), rx = find(x);
                    par[ry] = rx; sum[rx] += sum[ry];
                }
            best = max(best, sum[find(x)]);                     // segments only grow, so max only grows
            ans[i - 1] = best;                                  // state right after removal i-1
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a = {1,2,5,6,1}, q = {0,3,2,4,1}; if (Solution().maximumSegmentSum(a, q) != vector<long long>{14,7,2,2,0}) { ok = false; cout << "FAIL 2382 ex1\n"; } }
    { vector<int> a = {3,2,11,1}, q = {3,2,1,0}; if (Solution().maximumSegmentSum(a, q) != vector<long long>{16,5,3,0}) { ok = false; cout << "FAIL 2382 ex2\n"; } }
    mt19937 rng(19);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> a(n), q(n); for (auto& x : a) x = rng() % 20 + 1; iota(q.begin(), q.end(), 0); shuffle(q.begin(), q.end(), rng);
        vector<long long> exp; vector<int> alive(n, 1);
        for (int i = 0; i < n; i++) { alive[q[i]] = 0; long long b = 0, cur = 0; for (int j = 0; j < n; j++) { cur = alive[j] ? cur + a[j] : 0; b = max(b, cur); } exp.push_back(b); }
        if (Solution().maximumSegmentSum(a, q) != exp) { ok = false; cout << "FAIL 2382 brute\n"; }
    }
    if (ok) cout << "OK 2382\n";
}
