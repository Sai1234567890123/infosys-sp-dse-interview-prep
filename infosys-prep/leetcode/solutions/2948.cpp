// LC 2948 Make Lexicographically Smallest Array by Swapping Elements
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> lexicographicallySmallestArray(vector<int>& nums, int limit) {
        int n = nums.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return nums[a] < nums[b]; });  // indices by value
        vector<int> res(n);
        for (int i = 0; i < n; ) {
            // In sorted order, neighbours within limit chain together: the whole run can be
            // permuted freely (swaps are transitive), and nothing outside the run can join it.
            int j = i + 1;
            while (j < n && nums[idx[j]] - nums[idx[j - 1]] <= limit) j++;
            vector<int> pos(idx.begin() + i, idx.begin() + j);
            sort(pos.begin(), pos.end());                     // positions this group occupies
            for (int k = 0; k < j - i; k++) res[pos[k]] = nums[idx[i + k]];   // smallest value to earliest slot
            i = j;
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(vector<int> a, int lim) {   // components of the "can swap" graph via DSU
    int n = a.size(); vector<int> p(n); iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (abs(a[i] - a[j]) <= lim) p[f(i)] = f(j);
    map<int, vector<int>> g; for (int i = 0; i < n; i++) g[f(i)].push_back(i);
    vector<int> r(n);
    for (auto& [k, v] : g) { vector<int> vals; for (int i : v) vals.push_back(a[i]); sort(vals.begin(), vals.end()); for (size_t t = 0; t < v.size(); t++) r[v[t]] = vals[t]; }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{1,5,3,9,8}; ok &= Solution().lexicographicallySmallestArray(a, 2) == vector<int>{1,3,5,8,9}; }
    { vector<int> a{1,7,6,18,2,1}; ok &= Solution().lexicographicallySmallestArray(a, 3) == vector<int>{1,6,7,18,1,2}; }
    { vector<int> a{1,7,28,19,10}; ok &= Solution().lexicographicallySmallestArray(a, 3) == vector<int>{1,7,28,19,10}; }
    mt19937 rng(109);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 30;
        int lim = 1 + rng() % 5;
        if (Solution().lexicographicallySmallestArray(a, lim) != brute(a, lim)) ok = false;
    }
    cout << (ok ? "OK 2948" : "FAIL 2948") << "\n";
}
