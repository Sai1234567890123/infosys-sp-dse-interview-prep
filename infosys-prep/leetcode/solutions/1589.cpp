// LC 1589 Maximum Sum Obtained of Any Permutation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSumRangeQuery(vector<int>& nums, vector<vector<int>>& requests) {
        const long long MOD = 1e9 + 7;
        int n = nums.size();
        vector<long long> freq(n + 1, 0);              // difference array
        for (auto& r : requests) { freq[r[0]]++; freq[r[1] + 1]--; }
        for (int i = 1; i < n; i++) freq[i] += freq[i - 1];   // freq[i] = how many requests cover i
        freq.pop_back();
        sort(freq.begin(), freq.end());
        sort(nums.begin(), nums.end());
        long long ans = 0;                             // largest value goes to the most-used index
        for (int i = 0; i < n; i++) ans = (ans + freq[i] % MOD * nums[i]) % MOD;
        return (int)ans;
    }
};
// ---- tests ----
long long brute(vector<int> a, const vector<vector<int>>& rq) {
    sort(a.begin(), a.end()); long long best = 0;
    do {
        long long s = 0; for (auto& r : rq) for (int i = r[0]; i <= r[1]; i++) s += a[i];
        best = max(best, s);
    } while (next_permutation(a.begin(), a.end()));
    return best % 1000000007;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4,5}; vector<vector<int>> r{{1,3},{0,1}}; ok &= Solution().maxSumRangeQuery(a, r) == 19; }
    { vector<int> a{1,2,3,4,5,6}; vector<vector<int>> r{{0,1}}; ok &= Solution().maxSumRangeQuery(a, r) == 11; }
    { vector<int> a{1,2,3,4,5,10}; vector<vector<int>> r{{0,2},{1,3},{1,1}}; ok &= Solution().maxSumRangeQuery(a, r) == 47; }
    mt19937 rng(127);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; vector<int> a(n); for (auto &x : a) x = rng() % 20;
        int m = 1 + rng() % 4; vector<vector<int>> r(m);
        for (auto &v : r) { int s = rng() % n, e = s + rng() % (n - s); v = {s, e}; }
        vector<int> b = a;
        if (Solution().maxSumRangeQuery(b, r) != brute(a, r)) ok = false;
    }
    cout << (ok ? "OK 1589" : "FAIL 1589") << "\n";
}
