// LC 2680 Maximum OR
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumOr(vector<int>& nums, int k) {
        int n = nums.size();
        // suf[i] = OR of nums[i..n-1]
        vector<long long> suf(n + 1, 0);
        for (int i = n - 1; i >= 0; i--) suf[i] = suf[i + 1] | nums[i];
        long long pre = 0, best = 0;
        for (int i = 0; i < n; i++) {
            // all k doublings go to one element: shifting it gives the highest possible top bit
            best = max(best, pre | ((long long)nums[i] << k) | suf[i + 1]);
            pre |= nums[i];
        }
        return best;
    }
};
// ---- tests ----
long long brute(vector<long long> a, int k) { // try every distribution of at most k doublings
    long long best = 0; for (auto x : a) best |= x;
    if (k == 0) return best;
    for (size_t i = 0; i < a.size(); i++) { a[i] *= 2; best = max(best, brute(a, k - 1)); a[i] /= 2; }
    return best;
}
int main() {
    bool ok = true;
    vector<int> a = {12,9}, b = {8,1,2};
    if (Solution().maximumOr(a, 1) != 30) { ok = false; cout << "FAIL 2680 ex1\n"; }
    if (Solution().maximumOr(b, 2) != 35) { ok = false; cout << "FAIL 2680 ex2\n"; }
    mt19937 rng(4);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 4 + 1, k = rng() % 3 + 1; vector<int> v(n); vector<long long> w(n);
        for (int i = 0; i < n; i++) w[i] = v[i] = rng() % 40 + 1;
        if (Solution().maximumOr(v, k) != brute(w, k)) { ok = false; cout << "FAIL 2680 brute\n"; break; }
    }
    if (ok) cout << "OK 2680\n";
}
