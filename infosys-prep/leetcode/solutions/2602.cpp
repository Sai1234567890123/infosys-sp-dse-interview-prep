// LC 2602 Minimum Operations to Make All Array Elements Equal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> minOperations(vector<int>& nums, vector<int>& queries) {
        int n = nums.size();
        sort(nums.begin(), nums.end());
        vector<long long> pre(n + 1, 0);                    // pre[i] = sum of the i smallest
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];
        vector<long long> ans;
        for (int q : queries) {
            long long x = q;
            int p = lower_bound(nums.begin(), nums.end(), q) - nums.begin();   // nums[0..p-1] < q
            long long up = x * p - pre[p];                    // raise the small ones to q
            long long down = (pre[n] - pre[p]) - x * (n - p); // lower the big ones to q
            ans.push_back(up + down);
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { Solution s; vector<int> a = {3,1,6,8}, q = {1,5}; if (s.minOperations(a, q) != vector<long long>{14,10}) { ok = false; cout << "FAIL 2602 ex1\n"; } }
    { Solution s; vector<int> a = {2,9,6,3}, q = {10}; if (s.minOperations(a, q) != vector<long long>{20}) { ok = false; cout << "FAIL 2602 ex2\n"; } }
    mt19937 rng(2602);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 10 + 1, m = rng() % 10 + 1; vector<int> a(n), q(m);
        for (int& x : a) x = rng() % 1000000000 + 1;
        for (int& x : q) x = rng() % 1000000000 + 1;
        if (it % 2) { for (int& x : a) x = x % 10 + 1; for (int& x : q) x = x % 10 + 1; }
        vector<long long> e; for (int x : q) { long long s = 0; for (int y : a) s += llabs((long long)x - y); e.push_back(s); }
        Solution s; if (s.minOperations(a, q) != e) { ok = false; cout << "FAIL 2602 brute\n"; }
    }
    if (ok) cout << "OK 2602\n";
}
