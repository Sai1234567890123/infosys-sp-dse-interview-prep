// LC 852 Peak Index in a Mountain Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int peakIndexInMountainArray(vector<int>& arr) {
        int lo = 0, hi = arr.size() - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (arr[mid] < arr[mid + 1]) lo = mid + 1; // still climbing: peak is to the right
            else hi = mid;                             // descending: peak is mid or to the left
        }
        return lo;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<int>> in = {{0,1,0},{0,2,1,0},{0,10,5,2}}; vector<int> out = {1,1,1};
    for (int i = 0; i < 3; i++) if (Solution().peakIndexInMountainArray(in[i]) != out[i]) { ok = false; cout << "FAIL 852 ex" << i + 1 << "\n"; }
    mt19937 rng(12);
    for (int it = 0; it < 400 && ok; it++) {
        int n = rng() % 10 + 3, p = rng() % (n - 2) + 1; vector<int> a(n); a[p] = 1000;
        for (int i = p - 1; i >= 0; i--) a[i] = a[i + 1] - 1 - rng() % 5;
        for (int i = p + 1; i < n; i++) a[i] = a[i - 1] - 1 - rng() % 5;
        if (Solution().peakIndexInMountainArray(a) != p) { ok = false; cout << "FAIL 852 brute\n"; }
    }
    if (ok) cout << "OK 852\n";
}
