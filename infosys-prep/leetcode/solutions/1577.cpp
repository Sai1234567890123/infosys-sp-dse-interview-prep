// LC 1577 Number of Ways Where Square of Number Is Equal to Product of Two Numbers
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // number of (i, j<k) with a[i]^2 == b[j] * b[k]
    long long count(vector<int>& a, vector<int>& b) {
        unordered_map<long long, int> sq;          // square value -> how many indices give it
        for (int x : a) sq[1LL * x * x]++;
        long long res = 0;
        for (int j = 0; j < (int)b.size(); j++)
            for (int k = j + 1; k < (int)b.size(); k++) {
                auto it = sq.find(1LL * b[j] * b[k]);   // product up to 1e10: needs long long
                if (it != sq.end()) res += it->second;
            }
        return res;
    }
public:
    int numTriplets(vector<int>& nums1, vector<int>& nums2) {
        return count(nums1, nums2) + count(nums2, nums1);   // type 1 + type 2
    }
};
// ---- tests ----
int brute(vector<int>& a, vector<int>& b) {
    int r = 0;
    for (int t = 0; t < 2; t++) {
        auto& x = t ? b : a; auto& y = t ? a : b;
        for (size_t i = 0; i < x.size(); i++) for (size_t j = 0; j < y.size(); j++) for (size_t k = j + 1; k < y.size(); k++)
            if (1LL * x[i] * x[i] == 1LL * y[j] * y[k]) r++;
    }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{7,4}, b{5,2,8,9}; ok &= Solution().numTriplets(a, b) == 1; }
    { vector<int> a{1,1}, b{1,1,1}; ok &= Solution().numTriplets(a, b) == 9; }
    { vector<int> a{7,7,8,3}, b{1,2,9,7}; ok &= Solution().numTriplets(a, b) == 2; }
    mt19937 rng(43);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8, m = 1 + rng() % 8; vector<int> a(n), b(m);
        for (auto& x : a) x = 1 + rng() % 9;
        for (auto& x : b) x = 1 + rng() % 9;
        if (Solution().numTriplets(a, b) != brute(a, b)) ok = false;
    }
    cout << (ok ? "OK 1577" : "FAIL 1577") << "\n";
}
