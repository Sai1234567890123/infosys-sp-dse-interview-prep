// LC 3424 Minimum Cost to Make Arrays Identical
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minCost(vector<int>& arr, vector<int>& brr, long long k) {
        long long direct = 0;                       // option 1: never rearrange
        for (int i = 0; i < (int)arr.size(); i++) direct += llabs((long long)arr[i] - brr[i]);
        // option 2: pay k once, split into single elements => any permutation;
        // the cheapest matching pairs the sorted arrays position by position
        vector<int> a = arr, b = brr;
        sort(a.begin(), a.end()); sort(b.begin(), b.end());
        long long sorted = k;
        for (int i = 0; i < (int)a.size(); i++) sorted += llabs((long long)a[i] - b[i]);
        return min(direct, sorted);
    }
};
// ---- tests ----
long long brute(vector<int> a, vector<int> b, long long k) {
    long long d = 0; for (int i = 0; i < (int)a.size(); i++) d += llabs((long long)a[i] - b[i]);
    vector<int> p(a.size()); iota(p.begin(), p.end(), 0); long long best = LLONG_MAX;
    do { long long s = k; for (int i = 0; i < (int)a.size(); i++) s += llabs((long long)a[p[i]] - b[i]); best = min(best, s); } while (next_permutation(p.begin(), p.end()));
    return min(d, best);
}
int main() {
    bool ok = true;
    { vector<int> a{-7,9,5}, b{7,-2,-5}; ok &= Solution().minCost(a, b, 2) == 13; }
    { vector<int> a{2,1}, b{2,1}; ok &= Solution().minCost(a, b, 0) == 0; }
    mt19937 rng(13);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; vector<int> a(n), b(n);
        for (auto& x : a) x = (int)(rng() % 21) - 10;
        for (auto& x : b) x = (int)(rng() % 21) - 10;
        long long k = rng() % 30;
        if (Solution().minCost(a, b, k) != brute(a, b, k)) ok = false;
    }
    cout << (ok ? "OK 3424" : "FAIL 3424") << "\n";
}
