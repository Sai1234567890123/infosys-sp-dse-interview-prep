// LC 845 Longest Mountain in Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestMountain(vector<int>& arr) {
        int n = arr.size(), best = 0, i = 0;
        while (i + 1 < n) {
            int start = i;
            while (i + 1 < n && arr[i] < arr[i + 1]) i++;   // climb
            int peak = i;
            while (i + 1 < n && arr[i] > arr[i + 1]) i++;   // descend
            if (peak > start && i > peak) best = max(best, i - start + 1);  // need both sides
            if (i == start) i++;                             // flat step: move on
        }
        return best;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size(), best = 0;
    for (int l = 0; l < n; l++) for (int r = l + 2; r < n; r++)
        for (int p = l + 1; p < r; p++) {
            bool g = true;
            for (int k = l; k < p; k++) if (a[k] >= a[k + 1]) g = false;
            for (int k = p; k < r; k++) if (a[k] <= a[k + 1]) g = false;
            if (g) best = max(best, r - l + 1);
        }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{2,1,4,7,3,2,5}; ok &= Solution().longestMountain(a) == 5; }
    { vector<int> a{2,2,2}; ok &= Solution().longestMountain(a) == 0; }
    if (!ok) { cout << "FAIL 845 examples\n"; return 0; }
    mt19937 rng(11);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = rng() % 5;
        if (Solution().longestMountain(a) != brute(a)) { ok = false; break; }
    }
    cout << (ok ? "OK 845" : "FAIL 845 brute") << "\n";
}
