// LC 3209 Number of Subarrays With AND Value of K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countSubarrays(vector<int>& nums, int k) {
        // (value, count): AND values of all subarrays ending at the current index
        // ANDs only lose bits as the start moves left, so there are at most ~31 distinct values
        vector<pair<int, long long>> cur, nxt;
        long long ans = 0;
        for (int x : nums) {
            nxt.clear();
            nxt.push_back({x, 1});                         // the subarray [r, r]
            for (auto [v, c] : cur) {
                int nv = v & x;                            // extend each older subarray by x
                if (nxt.back().first == nv) nxt.back().second += c;   // equal values are adjacent
                else nxt.push_back({nv, c});
            }
            swap(cur, nxt);
            for (auto [v, c] : cur) if (v == k) ans += c;
        }
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int>& a, int k) {
    long long c = 0; int n = a.size();
    for (int i = 0; i < n; i++) { int v = -1; for (int j = i; j < n; j++) { v &= a[j]; if (v == k) c++; } }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{1,1,1}; ok &= Solution().countSubarrays(a, 1) == 6; }
    { vector<int> a{1,1,2}; ok &= Solution().countSubarrays(a, 1) == 3; }
    { vector<int> a{1,2,3}; ok &= Solution().countSubarrays(a, 2) == 2; }
    if (!ok) { cout << "FAIL 3209 examples\n"; return 0; }
    mt19937 rng(47);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 15; vector<int> a(n); for (auto &x : a) x = rng() % 16;
        int k = rng() % 16;
        if (Solution().countSubarrays(a, k) != brute(a, k)) { cout << "FAIL 3209 brute\n"; return 0; }
    }
    cout << "OK 3209\n";
}
