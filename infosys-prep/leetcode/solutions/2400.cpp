// LC 2400 Number of Ways to Reach a Position After Exactly k Steps
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfWays(int startPos, int endPos, int k) {
        const int MOD = 1e9 + 7;
        int d = abs(endPos - startPos);
        // right - left = d and right + left = k  ->  right = (k + d) / 2
        if (d > k || (k + d) % 2) return 0;
        int r = (k + d) / 2;
        // answer = C(k, r): choose which steps go right (Pascal's triangle row by row)
        vector<int> row(k + 1, 0);
        row[0] = 1;
        for (int i = 1; i <= k; i++)
            for (int j = i; j >= 1; j--) row[j] = (row[j] + row[j - 1]) % MOD;
        return row[r];
    }
};
// ---- tests ----
long long brute(int s, int e, int k) {   // DP over positions
    map<int, long long> cur{{s, 1}};
    for (int i = 0; i < k; i++) { map<int, long long> nx; for (auto [p, c] : cur) { nx[p - 1] = (nx[p - 1] + c) % 1000000007; nx[p + 1] = (nx[p + 1] + c) % 1000000007; } cur = nx; }
    return cur.count(e) ? cur[e] : 0;
}
int main() {
    bool ok = true;
    if (Solution().numberOfWays(1, 2, 3) != 3) { ok = false; cout << "FAIL 2400 ex1\n"; }
    if (Solution().numberOfWays(2, 5, 10) != 0) { ok = false; cout << "FAIL 2400 ex2\n"; }
    mt19937 rng(18);
    for (int t = 0; t < 300; t++) {
        int s = rng() % 50 + 1, e = rng() % 50 + 1, k = rng() % 60 + 1;
        if (Solution().numberOfWays(s, e, k) != brute(s, e, k)) { ok = false; cout << "FAIL 2400 brute\n"; break; }
    }
    if (ok) cout << "OK 2400\n";
}
