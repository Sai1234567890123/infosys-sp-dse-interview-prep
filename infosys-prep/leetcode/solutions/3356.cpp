// LC 3356 Zero Array Transformation II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minZeroArray(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size(), q = queries.size();
        vector<long long> diff(n + 1, 0);   // difference array of the decrement capacity
        long long cur = 0;                  // capacity available at index i from the queries used so far
        int k = 0;                          // number of queries used
        for (int i = 0; i < n; i++) {
            cur += diff[i];
            // take more queries (in order) until index i can be brought down to 0
            while (cur < nums[i]) {
                if (k == q) return -1;
                int l = queries[k][0], r = queries[k][1], v = queries[k][2];
                k++;
                if (r < i) continue;                    // range already passed: useless for the rest
                if (l <= i) cur += v;                   // covers i right now
                else diff[l] += v;                      // starts later
                diff[r + 1] -= v;
            }
        }
        return k;
    }
};
// ---- tests ----
int brute(vector<int>& nums, vector<vector<int>>& qs) {
    int n = nums.size();
    for (int k = 0; k <= (int)qs.size(); k++) {
        bool ok = true;
        for (int i = 0; i < n && ok; i++) {
            long long s = 0; for (int j = 0; j < k; j++) if (qs[j][0] <= i && i <= qs[j][1]) s += qs[j][2];
            if (s < nums[i]) ok = false;
        }
        if (ok) return k;
    }
    return -1;
}
int main() {
    bool ok = true;
    {
        vector<int> a = {2,0,2}; vector<vector<int>> qs = {{0,2,1},{0,2,1},{1,1,3}};
        if (Solution().minZeroArray(a, qs) != 2) { ok = false; cout << "FAIL 3356 ex1\n"; }
    }
    {
        vector<int> a = {4,3,2,1}; vector<vector<int>> qs = {{1,3,2},{0,2,1}};
        if (Solution().minZeroArray(a, qs) != -1) { ok = false; cout << "FAIL 3356 ex2\n"; }
    }
    mt19937 rng(9);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 8 + 1, m = rng() % 10 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 6;
        vector<vector<int>> qs(m);
        for (auto& qq : qs) { int l = rng() % n, r = rng() % n; if (l > r) swap(l, r); qq = {l, r, (int)(rng() % 5) + 1}; }
        if (Solution().minZeroArray(a, qs) != brute(a, qs)) { ok = false; cout << "FAIL 3356 brute\n"; }
    }
    if (ok) cout << "OK 3356\n";
}
