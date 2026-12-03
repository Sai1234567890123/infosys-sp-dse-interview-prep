// LC 3255 Find the Power of K-Size Subarrays II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> resultsArray(vector<int>& nums, int k) {
        int n = nums.size(), run = 0;          // run = length of the consecutive +1 streak ending at i
        vector<int> res;
        res.reserve(n - k + 1);
        for (int i = 0; i < n; i++) {
            run = (i > 0 && nums[i] == nums[i - 1] + 1) ? run + 1 : 1;
            if (i >= k - 1) res.push_back(run >= k ? nums[i] : -1);   // window [i-k+1, i]
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    { vector<int> a{1,2,3,4,3,2,5}; if (s.resultsArray(a, 3) != vector<int>{3,4,-1,-1,-1}) ok = false; }
    { vector<int> a{2,2,2,2,2}; if (s.resultsArray(a, 4) != vector<int>{-1,-1}) ok = false; }
    { vector<int> a{3,2,3,2,3,2}; if (s.resultsArray(a, 2) != vector<int>{-1,3,-1,3,-1}) ok = false; }
    mt19937 rng(23);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 1, k = rng() % n + 1; vector<int> a(n); a[0] = rng() % 5 + 1;
        for (int i = 1; i < n; i++) a[i] = (rng() % 3) ? a[i - 1] + 1 : rng() % 8 + 1;
        vector<int> e;
        for (int i = 0; i + k <= n; i++) { bool g = true; for (int j = i + 1; j < i + k; j++) if (a[j] != a[j - 1] + 1) g = false; e.push_back(g ? a[i + k - 1] : -1); }
        if (s.resultsArray(a, k) != e) ok = false;
    }
    puts(ok ? "OK 3255" : "FAIL 3255");
}
