// LC 1846 Maximum Element After Decreasing and Rearranging
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumElementAfterDecrementingAndRearranging(vector<int>& arr) {
        sort(arr.begin(), arr.end());
        int cur = 0;                                 // value placed at the previous position
        for (int x : arr) cur = min(x, cur + 1);     // first becomes 1, each next grows by at most 1
        return cur;
    }
};
// ---- tests ----
int brute(vector<int> a) {   // every order, each element as large as allowed
    sort(a.begin(), a.end()); int best = 0;
    do { int cur = 0, mx = 0; for (int x : a) { cur = min(x, cur + 1); mx = max(mx, cur); } best = max(best, mx); }
    while (next_permutation(a.begin(), a.end()));
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{2,2,1,2,1}; ok &= Solution().maximumElementAfterDecrementingAndRearranging(a) == 2; }
    { vector<int> a{100,1,1000}; ok &= Solution().maximumElementAfterDecrementingAndRearranging(a) == 3; }
    { vector<int> a{1,2,3,4,5}; ok &= Solution().maximumElementAfterDecrementingAndRearranging(a) == 5; }
    mt19937 rng(103);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 7; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 8;
        int b = brute(a);
        if (Solution().maximumElementAfterDecrementingAndRearranging(a) != b) ok = false;
    }
    cout << (ok ? "OK 1846" : "FAIL 1846") << "\n";
}
