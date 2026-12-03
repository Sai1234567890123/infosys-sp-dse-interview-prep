// LC 3036 Number of Subarrays That Match a Pattern II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countMatchingSubarrays(vector<int>& nums, vector<int>& pattern) {
        int n = nums.size(), m = pattern.size();
        // turn nums into its sequence of comparisons (-1, 0, 1); then it is plain pattern matching
        vector<int> d(n - 1);
        for (int i = 0; i + 1 < n; i++) d[i] = (nums[i + 1] > nums[i]) - (nums[i + 1] < nums[i]);
        // KMP failure function of pattern
        vector<int> fail(m, 0);
        for (int i = 1, k = 0; i < m; i++) {
            while (k && pattern[i] != pattern[k]) k = fail[k - 1];
            if (pattern[i] == pattern[k]) k++;
            fail[i] = k;
        }
        int cnt = 0;
        for (int i = 0, k = 0; i < n - 1; i++) {
            while (k && d[i] != pattern[k]) k = fail[k - 1];
            if (d[i] == pattern[k]) k++;
            if (k == m) { cnt++; k = fail[k - 1]; }
        }
        return cnt;
    }
};
// ---- tests ----
int brute(vector<int>& a, vector<int>& p) {
    int n = a.size(), m = p.size(), c = 0;
    for (int i = 0; i + m < n; i++) {
        bool g = true;
        for (int k = 0; k < m; k++) { int d = (a[i + k + 1] > a[i + k]) - (a[i + k + 1] < a[i + k]); if (d != p[k]) g = false; }
        c += g;
    }
    return c;
}
int main() {
    bool ok = true;
    vector<int> a = {1,2,3,4,5,6}, pa = {1,1}, b = {1,4,4,1,3,5,5,3}, pb = {1,0,-1};
    if (Solution().countMatchingSubarrays(a, pa) != 4) { ok = false; cout << "FAIL 3036 ex1\n"; }
    if (Solution().countMatchingSubarrays(b, pb) != 2) { ok = false; cout << "FAIL 3036 ex2\n"; }
    mt19937 rng(31);
    for (int t = 0; t < 1000 && ok; t++) {
        int n = rng() % 15 + 2, m = rng() % (n - 1) + 1; vector<int> v(n), p(m);
        for (auto& x : v) x = rng() % 3 + 1;
        for (auto& x : p) x = (int)(rng() % 3) - 1;
        if (brute(v, p) != Solution().countMatchingSubarrays(v, p)) { ok = false; cout << "FAIL 3036 brute\n"; }
    }
    if (ok) cout << "OK 3036\n";
}
