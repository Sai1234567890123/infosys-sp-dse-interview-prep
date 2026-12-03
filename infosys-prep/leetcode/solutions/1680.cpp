// LC 1680 Concatenation of Consecutive Binary Numbers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int concatenatedBinary(int n) {
        const long long MOD = 1e9 + 7;
        long long ans = 0;
        int bits = 0;
        for (int i = 1; i <= n; i++) {
            if ((i & (i - 1)) == 0) bits++;           // i is a power of two: one more bit needed
            ans = ((ans << bits) | i) % MOD;          // shift left to make room, then append i
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int n, int e) { if (Solution().concatenatedBinary(n) != e) ok = false, cout << "FAIL 1680 ex\n"; };
    chk(1, 1); chk(3, 27); chk(12, 505379714);
    if (ok) cout << "OK 1680\n";
}
