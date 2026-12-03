// LC 2111 Minimum Operations to Make the Array K-Increasing
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int kIncreasing(vector<int>& arr, int k) {
        int n = arr.size(), keep = 0;
        for (int s = 0; s < k; s++) {           // positions s, s+k, s+2k, ... form one independent chain
            vector<int> tails;                  // tails[L]: smallest last value of a non-decreasing run of length L+1
            for (int i = s; i < n; i += k) {
                auto it = upper_bound(tails.begin(), tails.end(), arr[i]);   // upper_bound allows equal values
                if (it == tails.end()) tails.push_back(arr[i]);
                else *it = arr[i];
            }
            keep += tails.size();               // elements we can leave unchanged
        }
        return n - keep;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{5,4,3,2,1}; ok &= Solution().kIncreasing(a, 1) == 4; }
    { vector<int> a{4,1,5,2,6,2}; ok &= Solution().kIncreasing(a, 2) == 0; }
    { vector<int> a{4,1,5,2,6,2}; ok &= Solution().kIncreasing(a, 3) == 2; }
    mt19937 rng(2111);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10, k = 1 + rng() % n; vector<int> a(n); for (auto& x : a) x = 1 + rng() % n;
        int e = n;
        for (int s = 0; s < k; s++) {
            vector<int> c; for (int i = s; i < n; i += k) c.push_back(a[i]);
            vector<int> L(c.size(), 1); int b = 0;
            for (size_t i = 0; i < c.size(); i++) { for (size_t j = 0; j < i; j++) if (c[j] <= c[i]) L[i] = max(L[i], L[j] + 1); b = max(b, L[i]); }
            e -= b;
        }
        if (Solution().kIncreasing(a, k) != e) { ok = false; cout << "FAIL 2111 brute\n"; }
    }
    cout << (ok ? "OK 2111" : "FAIL 2111") << "\n";
}
