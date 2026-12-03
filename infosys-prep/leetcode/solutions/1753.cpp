// LC 1753 Maximum Score From Removing Stones
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumScore(int a, int b, int c) {
        int p[3] = {a, b, c};
        sort(p, p + 3);
        // if the largest pile is at least the other two together, each move uses one small stone
        if (p[0] + p[1] <= p[2]) return p[0] + p[1];
        // otherwise we can always pair stones until at most one is left over
        return (a + b + c) / 2;
    }
};
// ---- tests ----
int memo[13][13][13];
int go(int a, int b, int c) {
    int &r = memo[a][b][c]; if (r != -1) return r;
    r = 0;
    if (a && b) r = max(r, 1 + go(a - 1, b - 1, c));
    if (a && c) r = max(r, 1 + go(a - 1, b, c - 1));
    if (b && c) r = max(r, 1 + go(a, b - 1, c - 1));
    return r;
}
int main() {
    bool ok = true;
    ok &= Solution().maximumScore(2, 4, 6) == 6;
    ok &= Solution().maximumScore(4, 4, 6) == 7;
    ok &= Solution().maximumScore(1, 8, 8) == 8;
    if (!ok) cout << "FAIL 1753 example\n";
    memset(memo, -1, sizeof memo);
    for (int a = 1; a <= 12 && ok; a++) for (int b = 1; b <= 12 && ok; b++) for (int c = 1; c <= 12 && ok; c++)
        if (Solution().maximumScore(a, b, c) != go(a, b, c)) { ok = false; cout << "FAIL 1753 brute\n"; }
    if (ok) cout << "OK 1753\n";
}
