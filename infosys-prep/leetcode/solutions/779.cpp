// LC 779 K-th Symbol in Grammar
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int kthGrammar(int n, int k) {
        // Symbol at 0-based position p of any row: its parent is p/2, and it is flipped
        // from the parent exactly when p is odd (0 -> 01, 1 -> 10). Walking up to the root
        // counts the 1 bits of p, so the symbol is the parity of popcount(k-1).
        return __builtin_popcount(k - 1) & 1;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int n, int k, int want, const char* tag) {
        int r = Solution().kthGrammar(n, k);
        if (r != want) { ok = false; cout << "FAIL 779 " << tag << " n=" << n << " k=" << k << "\n"; }
    };
    chk(1, 1, 0, "ex1");
    chk(2, 1, 0, "ex2");
    chk(2, 2, 1, "ex3");
    string row = "0";
    for (int n = 1; n <= 14; n++) {       // build rows literally and compare every position
        for (int k = 1; k <= (int)row.size(); k++) chk(n, k, row[k - 1] - '0', "brute");
        string nxt; for (char c : row) nxt += (c == '0') ? "01" : "10";
        row = nxt;
    }
    chk(30, 1 << 29, 1, "big");           // 2^29 - 1 has 29 ones -> odd
    cout << (ok ? "OK 779" : "FAIL 779") << "\n";
}
