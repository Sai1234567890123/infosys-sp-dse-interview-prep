// LC 1646 Get Maximum in Generated Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int getMaximumGenerated(int n) {
        if (n == 0) return 0;
        vector<int> a(n + 1);
        a[0] = 0; a[1] = 1;
        int best = 1;
        for (int i = 2; i <= n; i++) {
            if (i % 2 == 0) a[i] = a[i / 2];                 // a[2k] = a[k]
            else a[i] = a[i / 2] + a[i / 2 + 1];             // a[2k+1] = a[k] + a[k+1]
            best = max(best, a[i]);
        }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<int> in = {7,2,3}, out = {3,1,2};
    for (int i = 0; i < 3; i++) if (Solution().getMaximumGenerated(in[i]) != out[i]) { ok = false; cout << "FAIL 1646 ex" << i + 1 << "\n"; }
    if (Solution().getMaximumGenerated(0) != 0) { ok = false; cout << "FAIL 1646 n=0\n"; }
    if (ok) cout << "OK 1646\n";
}
