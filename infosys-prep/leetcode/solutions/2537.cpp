// LC 2537 Count the Number of Good Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countGood(vector<int>& nums, int k) {
        unordered_map<int, int> cnt;
        long long pairs = 0, res = 0;
        int n = nums.size(), l = 0;
        for (int r = 0; r < n; r++) {
            pairs += cnt[nums[r]]++;                 // new element pairs with each equal one in window
            while (pairs >= k) {                     // window [l, r] is good: so is [l, r'] for every r' >= r
                res += n - r;
                pairs -= --cnt[nums[l]];             // remove nums[l] and its pairs
                l++;
            }
        }
        return res;
    }
};
// ---- tests ----
long long brute(vector<int>& v, int k) {
    long long r = 0; int n = v.size();
    for (int i = 0; i < n; i++) { map<int,int> c; long long p = 0; for (int j = i; j < n; j++) { p += c[v[j]]++; if (p >= k) r++; } }
    return r;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,1,1,1,1}, b = {3,1,4,3,2,2,4};
    ok &= sol.countGood(a, 10) == 1;
    ok &= sol.countGood(b, 2) == 4;
    mt19937 rng(22);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 12 + 1, k = rng() % 6 + 1; vector<int> v(n); for (int& x : v) x = rng() % 4 + 1;
        if (sol.countGood(v, k) != brute(v, k)) ok = false;
    }
    puts(ok ? "OK 2537" : "FAIL 2537");
}
