// LC 658 Find K Closest Elements
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findClosestElements(vector<int>& arr, int k, int x) {
        // the answer is a window arr[lo .. lo+k-1]; binary search its left end
        int lo = 0, hi = (int)arr.size() - k;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            // compare the element leaving (arr[mid]) with the one entering (arr[mid+k])
            if (x - arr[mid] > arr[mid + k] - x) lo = mid + 1;   // arr[mid+k] is strictly closer: shift right
            else hi = mid;                                      // ties keep the smaller element
        }
        return vector<int>(arr.begin() + lo, arr.begin() + lo + k);
    }
};
// ---- tests ----
vector<int> brute(vector<int> a, int k, int x) {
    stable_sort(a.begin(), a.end(), [&](int p, int q) { int dp = abs(p - x), dq = abs(q - x); return dp != dq ? dp < dq : p < q; });
    a.resize(k); sort(a.begin(), a.end()); return a;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4,5}; ok &= Solution().findClosestElements(a, 4, 3) == vector<int>({1,2,3,4}); }
    { vector<int> a{1,1,2,3,4,5}; ok &= Solution().findClosestElements(a, 4, -1) == vector<int>({1,1,2,3}); }
    if (!ok) cout << "FAIL 658 example\n";
    mt19937 rng(101);
    for (int it = 0; it < 600 && ok; it++) {
        int n = 1 + rng() % 10, k = 1 + rng() % n, x = (int)(rng() % 25) - 12; vector<int> a(n);
        for (auto &v : a) v = (int)(rng() % 21) - 10;
        sort(a.begin(), a.end());
        if (Solution().findClosestElements(a, k, x) != brute(a, k, x)) { ok = false; cout << "FAIL 658 brute\n"; }
    }
    if (ok) cout << "OK 658\n";
}
