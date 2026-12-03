// LC 3234 Count the Number of Substrings With Dominant Ones
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfSubstrings(string s) {
        int n = s.size();
        vector<int> zeros;
        for (int i = 0; i < n; i++) if (s[i] == '0') zeros.push_back(i);
        int Z = zeros.size();
        long long ans = 0;
        int idx = 0;                                   // first zero at position >= l
        for (int l = 0; l < n; l++) {
            while (idx < Z && zeros[idx] < l) idx++;
            // a dominant substring has z zeros with z*z + z <= length <= n, so z <= sqrt(n)
            for (int z = 0; (long long)z * z + z <= n; z++) {
                if (z > 0 && idx + z - 1 >= Z) break;              // not enough zeros left
                int start = (z == 0) ? l : zeros[idx + z - 1];      // r must include the z-th zero
                int end = (idx + z < Z) ? zeros[idx + z] - 1 : n - 1; // ...and stop before the next zero
                // ones = (r - l + 1) - z >= z*z  <=>  r >= l + z*z + z - 1
                long long lo = max<long long>(start, (long long)l + z * z + z - 1);
                if (lo <= end) ans += end - lo + 1;
            }
        }
        return (int)ans;
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(), c = 0;
    for (int l = 0; l < n; l++) { int o = 0, z = 0; for (int r = l; r < n; r++) { (s[r] == '1' ? o : z)++; if (o >= z * z) c++; } }
    return c;
}
int main() {
    bool ok = true;
    ok &= Solution().numberOfSubstrings("00011") == 5;
    ok &= Solution().numberOfSubstrings("101101") == 16;
    mt19937 rng(37);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 60, p = rng() % 100; string s;
        for (int i = 0; i < n; i++) s += ((int)(rng() % 100) < p) ? '1' : '0';
        if (Solution().numberOfSubstrings(s) != brute(s)) { ok = false; cout << "mismatch " << s << "\n"; }
    }
    { string s(40000, '1'); ok &= Solution().numberOfSubstrings(s) == 40000LL * 40001 / 2; }
    cout << (ok ? "OK 3234" : "FAIL 3234") << "\n";
}
