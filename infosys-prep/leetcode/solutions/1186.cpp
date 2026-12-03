// LC 1186 Maximum Subarray Sum with One Deletion
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumSum(vector<int>& arr) {
        // keep = best sum of a subarray ending here with no deletion (Kadane)
        // del  = best sum ending here with exactly one element deleted
        int keep = arr[0], del = INT_MIN / 2, best = arr[0];
        for (size_t i = 1; i < arr.size(); i++) {
            int x = arr[i];
            del = max(del + x, keep);          // delete earlier and take x, or delete x itself
            keep = max(keep + x, x);
            best = max({best, keep, del});
        }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    { vector<int> a{1,-2,0,3}; if (s.maximumSum(a) != 4) ok = false; }
    { vector<int> a{1,-2,-2,3}; if (s.maximumSum(a) != 3) ok = false; }
    { vector<int> a{-1,-1,-1,-1}; if (s.maximumSum(a) != -1) ok = false; }
    mt19937 rng(36);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 9 + 1; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 21) - 10;
        int e = INT_MIN;
        for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
            int sm = 0; for (int k = i; k <= j; k++) sm += a[k];
            e = max(e, sm);
            if (j > i) for (int k = i; k <= j; k++) e = max(e, sm - a[k]);   // result stays non-empty
        }
        if (s.maximumSum(a) != e) ok = false;
    }
    puts(ok ? "OK 1186" : "FAIL 1186");
}
