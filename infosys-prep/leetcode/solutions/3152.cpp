// LC 3152 Special Array II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<bool> isArraySpecial(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        vector<int> bad(n, 0);                       // bad[i] = number of j in [1, i] with nums[j-1], nums[j] same parity
        for (int i = 1; i < n; i++) bad[i] = bad[i - 1] + ((nums[i] - nums[i - 1]) % 2 == 0);
        vector<bool> ans;
        for (auto& q : queries)                      // pairs inside [from, to] are j = from+1 .. to
            ans.push_back(bad[q[1]] - bad[q[0]] == 0);
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{3,4,1,2,6}; vector<vector<int>> q{{0,4}}; ok &= Solution().isArraySpecial(a, q) == vector<bool>({false}); }
    { vector<int> a{4,3,1,6}; vector<vector<int>> q{{0,2},{2,3}}; ok &= Solution().isArraySpecial(a, q) == vector<bool>({false,true}); }
    if (!ok) { cout << "FAIL 3152 examples\n"; return 0; }
    mt19937 rng(163);
    for (int it = 0; it < 300; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 9;
        vector<vector<int>> q; vector<bool> exp;
        for (int t = 0; t < 10; t++) { int f = rng() % n, to = rng() % n; if (f > to) swap(f, to); q.push_back({f, to});
            bool sp = true; for (int j = f + 1; j <= to; j++) if (a[j] % 2 == a[j-1] % 2) sp = false; exp.push_back(sp); }
        if (Solution().isArraySpecial(a, q) != exp) { cout << "FAIL 3152 brute\n"; return 0; }
    }
    cout << "OK 3152\n";
}
