// LC 1558 Minimum Numbers of Function Calls to Make Target Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(vector<int>& nums) {
        int adds = 0, maxBits = 0;
        for (int v : nums) {
            adds += __builtin_popcount(v);              // each 1-bit needs its own +1 call
            if (v) maxBits = max(maxBits, 32 - __builtin_clz(v));   // bit length of v
        }
        // doublings are shared by all elements: enough to shift the longest number into place
        return adds + max(0, maxBits - 1);
    }
};
// ---- tests ----
int brute(vector<int> tg) {   // BFS forward over small arrays (values <= 7)
    int n = tg.size(); auto enc = [&](vector<int>& a) { int k = 0; for (int v : a) k = k * 8 + v; return k; };
    vector<int> st(n, 0); int goal = enc(tg); map<int,int> d; d[enc(st)] = 0; queue<vector<int>> q; q.push(st);
    while (!q.empty()) { auto a = q.front(); q.pop(); int c = d[enc(a)]; if (enc(a) == goal) return c;
        vector<vector<int>> nx; auto b = a; bool okd = true; for (auto& v : b) { v *= 2; if (v > 7) okd = false; } if (okd) nx.push_back(b);
        for (int i = 0; i < n; i++) if (a[i] < 7) { auto e = a; e[i]++; nx.push_back(e); }
        for (auto& e : nx) if (!d.count(enc(e))) { d[enc(e)] = c + 1; q.push(e); } }
    return -1;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int exp) { int r = Solution().minOperations(a); if (r != exp) { ok = false; printf("FAIL 1558 got %d exp %d\n", r, exp); } };
    chk({1,5}, 5); chk({2,2}, 3); chk({4,2,5}, 6); chk({0}, 0);
    mt19937 rng(17);
    for (int t = 0; t < 300; t++) { int n = rng() % 3 + 1; vector<int> a(n); for (auto& v : a) v = rng() % 8; chk(a, brute(a)); }
    if (ok) puts("OK 1558");
}
