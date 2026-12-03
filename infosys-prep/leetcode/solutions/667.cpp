// LC 667 Beautiful Arrangement II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> constructArray(int n, int k) {
        vector<int> res;
        int lo = 1, hi = k + 1;
        // zig-zag 1, k+1, 2, k, 3, ... uses differences k, k-1, ..., 1 (k distinct values)
        for (int t = 0; t <= k; t++) res.push_back(t % 2 == 0 ? lo++ : hi--);
        // the rest in increasing order: the first jump is <= k and then only 1s, all already used
        for (int v = k + 2; v <= n; v++) res.push_back(v);
        return res;
    }
};
// ---- tests ----
bool valid(int n, int k, vector<int> a) {
    if ((int)a.size() != n) return false;
    set<int> d; for (int i = 0; i + 1 < n; i++) d.insert(abs(a[i] - a[i+1]));
    sort(a.begin(), a.end()); for (int i = 0; i < n; i++) if (a[i] != i + 1) return false;
    return (int)d.size() == k;
}
int main() {
    bool ok = true;
    { Solution s; if (!valid(3, 1, s.constructArray(3, 1))) { ok = false; cout << "FAIL 667 ex1\n"; } }
    { Solution s; if (!valid(3, 2, s.constructArray(3, 2))) { ok = false; cout << "FAIL 667 ex2\n"; } }
    for (int n = 2; n <= 40 && ok; n++) for (int k = 1; k < n; k++) { Solution s; if (!valid(n, k, s.constructArray(n, k))) { ok = false; cout << "FAIL 667 n=" << n << " k=" << k << "\n"; } }
    if (ok) cout << "OK 667\n";
}
