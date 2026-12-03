// LC 275 H-Index II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int hIndex(vector<int>& citations) {
        int n = citations.size(), lo = 0, hi = n;
        // find the first index i with citations[i] >= n - i; then h = n - i
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (citations[mid] >= n - mid) hi = mid;   // papers mid..n-1 (n - mid of them) all have >= n - mid
            else lo = mid + 1;
        }
        return n - lo;
    }
};
// ---- tests ----
int brute(const vector<int>& c) {
    int n = c.size(), best = 0;
    for (int h = 0; h <= n; h++) { int cnt = 0; for (int x : c) if (x >= h) cnt++; if (cnt >= h) best = h; }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{0,1,3,5,6}; if (Solution().hIndex(a) != 3) ok = false; }
    { vector<int> a{1,2,100}; if (Solution().hIndex(a) != 2) ok = false; }
    mt19937 rng(127);
    for (int it = 0; it < 1000 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = rng() % 15; sort(a.begin(), a.end());
        if (brute(a) != Solution().hIndex(a)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 275" : "FAIL 275") << "\n";
}
