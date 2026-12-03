// LC 1611 Minimum One Bit Operations to Make Integers Zero
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumOneBitOperations(int n) {
        // The allowed moves walk along the Gray code sequence, so the answer is the
        // position of n in that sequence: the inverse Gray code = n ^ (n>>1) ^ (n>>2) ^ ...
        int ans = 0;
        while (n) { ans ^= n; n >>= 1; }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().minimumOneBitOperations(3) != 2) { ok = false; cout << "FAIL 1611 ex1\n"; }
    if (Solution().minimumOneBitOperations(6) != 4) { ok = false; cout << "FAIL 1611 ex2\n"; }
    // brute: BFS from 0 over the two moves on 8-bit numbers (moves are reversible)
    const int M = 256; vector<int> d(M, -1); queue<int> q; d[0] = 0; q.push(0);
    while (!q.empty()) {
        int x = q.front(); q.pop();
        vector<int> nx = {x ^ 1};
        for (int i = 1; i < 8; i++) if ((x >> (i - 1) & 1) && (x & ((1 << (i - 1)) - 1)) == 0) nx.push_back(x ^ (1 << i));
        for (int y : nx) if (d[y] < 0) { d[y] = d[x] + 1; q.push(y); }
    }
    for (int x = 0; x < M && ok; x++) if (Solution().minimumOneBitOperations(x) != d[x]) { ok = false; cout << "FAIL 1611 brute " << x << "\n"; }
    if (ok) cout << "OK 1611\n";
}
