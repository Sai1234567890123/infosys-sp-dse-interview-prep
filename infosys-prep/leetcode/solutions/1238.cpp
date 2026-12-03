// LC 1238 Circular Permutation in Binary Representation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> circularPermutation(int n, int start) {
        vector<int> res(1 << n);
        // Gray code g(i) = i ^ (i >> 1) changes one bit per step and is cyclic;
        // XOR with start keeps that property and makes the sequence begin at start
        for (int i = 0; i < (1 << n); i++) res[i] = start ^ i ^ (i >> 1);
        return res;
    }
};
// ---- tests ----
bool valid(int n, int start, const vector<int>& p) {
    int N = 1 << n;
    if ((int)p.size() != N || p[0] != start) return false;
    vector<char> seen(N, 0);
    for (int v : p) { if (v < 0 || v >= N || seen[v]) return false; seen[v] = 1; }
    for (int i = 0; i < N; i++) if (__builtin_popcount(p[i] ^ p[(i + 1) % N]) != 1) return false;
    return true;
}
int main() {
    bool ok = true;
    ok &= valid(2, 3, Solution().circularPermutation(2, 3));
    ok &= valid(3, 2, Solution().circularPermutation(3, 2));
    for (int n = 1; n <= 16 && ok; n++)
        for (int s : {0, 1, (1 << n) - 1, (1 << n) / 3})
            if (!valid(n, s, Solution().circularPermutation(n, s))) { ok = false; cout << "bad " << n << " " << s << "\n"; }
    cout << (ok ? "OK 1238" : "FAIL 1238") << "\n";
}
