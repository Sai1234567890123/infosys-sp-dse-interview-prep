// LC 1053 Previous Permutation With One Swap
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> prevPermOpt1(vector<int>& arr) {
        int n = arr.size(), i = n - 2;
        while (i >= 0 && arr[i] <= arr[i + 1]) i--;   // rightmost i with a smaller value after it
        if (i < 0) return arr;                        // non-decreasing: already the smallest
        int j = n - 1;
        while (arr[j] >= arr[i]) j--;                 // largest value smaller than arr[i] (suffix is non-decreasing)
        while (arr[j - 1] == arr[j]) j--;             // leftmost copy of it gives the larger result
        swap(arr[i], arr[j]);
        return arr;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, vector<int> exp) { auto r = Solution().prevPermOpt1(v); if (r != exp) { ok = false; printf("FAIL 1053\n"); } };
    chk({3,2,1}, {3,1,2}); chk({1,1,5}, {1,1,5}); chk({1,9,4,6,7}, {1,7,4,6,9});
    mt19937 rng(23);
    for (int t = 0; t < 400; t++) {   // brute: try every swap, keep the largest result < arr
        int n = rng() % 7 + 1; vector<int> v(n); for (auto &x : v) x = rng() % 4 + 1;
        vector<int> best = v; bool found = false;
        for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) { auto u = v; swap(u[a], u[b]); if (u < v && (!found || u > best)) { best = u; found = true; } }
        chk(v, best);
    }
    if (ok) puts("OK 1053");
}
