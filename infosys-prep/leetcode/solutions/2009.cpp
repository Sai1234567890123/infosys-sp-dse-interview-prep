// LC 2009 Minimum Number of Operations to Make Array Continuous
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        vector<int> u = nums;
        sort(u.begin(), u.end());
        u.erase(unique(u.begin(), u.end()), u.end());   // duplicates must be changed anyway
        int keep = 0, r = 0, m = u.size();
        // final array is {x, x+1, ..., x+n-1}; try x = each distinct value, keep the ones inside
        for (int l = 0; l < m; l++) {
            while (r < m && u[r] <= (long long)u[l] + n - 1) r++;
            keep = max(keep, r - l);                     // distinct values in [u[l], u[l]+n-1]
        }
        return n - keep;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size(), best = n; set<int> s(a.begin(), a.end());
    for (int x = *min_element(a.begin(), a.end()) - n; x <= *max_element(a.begin(), a.end()); x++) {
        int in = 0; for (int v : s) if (v >= x && v <= x + n - 1) in++;
        best = min(best, n - in);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{4,2,5,3}; ok &= Solution().minOperations(a) == 0; }
    { vector<int> a{1,2,3,5,6}; ok &= Solution().minOperations(a) == 1; }
    { vector<int> a{1,10,100,1000}; ok &= Solution().minOperations(a) == 3; }
    mt19937 rng(107);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 20;
        if (Solution().minOperations(a) != brute(a)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2009" : "FAIL 2009") << "\n";
}
