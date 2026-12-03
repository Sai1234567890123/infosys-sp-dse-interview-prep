// LC 2571 Minimum Operations to Reduce an Integer to 0
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(int n) {
        int ops = 0;
        while (n > 0) {
            if ((n & 3) == 3) {        // lowest bits ...11: a run of ones, cheaper to add 1 and carry
                n += 1;
                ops++;
            } else {
                ops += n & 1;          // a lone 1 bit: subtract it
                n >>= 1;
            }
        }
        return ops;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().minOperations(39) != 3) { ok = false; printf("FAIL 2571 ex1\n"); }
    if (Solution().minOperations(54) != 3) { ok = false; printf("FAIL 2571 ex2\n"); }
    // brute: BFS from 0 with +-2^i moves on values in [0, 4096)
    const int LIM = 4096; vector<int> dist(LIM, -1); queue<int> q; dist[0] = 0; q.push(0);
    while (!q.empty()) { int v = q.front(); q.pop(); for (int i = 0; (1 << i) < LIM; i++) for (int w : {v + (1 << i), v - (1 << i)}) if (w >= 0 && w < LIM && dist[w] < 0) { dist[w] = dist[v] + 1; q.push(w); } }
    for (int n = 1; n < 1024; n++) if (Solution().minOperations(n) != dist[n]) { ok = false; printf("FAIL 2571 brute n=%d\n", n); break; }
    if (ok) printf("OK 2571\n");
}
