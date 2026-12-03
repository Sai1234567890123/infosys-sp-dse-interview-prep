// LC 3523 Make Array Non-decreasing
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumPossibleSize(vector<int>& nums) {
        // keep every element that is >= everything before it; each smaller element
        // is merged into the segment of the last kept element (its max stays the same)
        int kept = 0, runMax = 0;
        for (int x : nums) {
            if (x >= runMax) {
                kept++;
                runMax = x;
            }
        }
        return kept;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{4,2,5,3,5}; ok &= Solution().maximumPossibleSize(a) == 3; }
    { vector<int> a{1,2,3}; ok &= Solution().maximumPossibleSize(a) == 3; }
    mt19937 rng(53);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& v : a) v = 1 + rng() % 6;
        int want = 0;
        for (int mask = 0; mask < (1 << (n - 1)); mask++) {   // bit i set = cut after index i
            vector<int> b; int m = a[0];
            for (int i = 1; i < n; i++) { if (mask >> (i - 1) & 1) { b.push_back(m); m = a[i]; } else m = max(m, a[i]); }
            b.push_back(m);
            if (is_sorted(b.begin(), b.end())) want = max(want, (int)b.size());
        }
        if (Solution().maximumPossibleSize(a) != want) ok = false;
    }
    cout << (ok ? "OK 3523" : "FAIL 3523") << "\n";
}
