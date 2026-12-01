// LC 1663 Smallest String With A Given Numeric Value
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string getSmallestString(int n, int k) {
        string s(n, 'a');
        k -= n;                                // every position already holds 'a' (value 1)
        for (int i = n - 1; i >= 0 && k > 0; i--) {
            int add = min(k, 25);              // push the extra value to the back
            s[i] += add;
            k -= add;
        }
        return s;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int n, int k, string exp) { string r = Solution().getSmallestString(n, k); if (r != exp) { ok = false; printf("FAIL 1663 n=%d k=%d got %s exp %s\n", n, k, r.c_str(), exp.c_str()); } };
    chk(3, 27, "aay"); chk(5, 73, "aaszz");
    for (int n = 1; n <= 3; n++) {             // brute: enumerate strings in lexicographic order
        int tot = 1; for (int i = 0; i < n; i++) tot *= 26;
        map<int, string> first;
        for (int c = 0; c < tot; c++) { string s(n, 'a'); int x = c, sum = 0; for (int i = n - 1; i >= 0; i--) { s[i] += x % 26; x /= 26; } for (char ch : s) sum += ch - 'a' + 1; if (!first.count(sum)) first[sum] = s; }
        for (auto &[k, s] : first) chk(n, k, s);
    }
    if (ok) puts("OK 1663");
}
