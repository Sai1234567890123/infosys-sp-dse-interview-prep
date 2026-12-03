// LC 89 Gray Code
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> grayCode(int n) {
        vector<int> res;
        // i and i+1 differ in a block of low bits ending with one 0->1 change;
        // XOR with i>>1 cancels everything except that single highest changed bit
        for (int i = 0; i < (1 << n); i++) res.push_back(i ^ (i >> 1));
        return res;
    }
};
// ---- tests ----
bool valid(int n, const vector<int>& g) {
    int N = 1 << n;
    if ((int)g.size() != N || g[0] != 0) return false;
    vector<bool> seen(N, false);
    for (int i = 0; i < N; i++) {
        if (g[i] < 0 || g[i] >= N || seen[g[i]]) return false;
        seen[g[i]] = true;
        if (__builtin_popcount(g[i] ^ g[(i + 1) % N]) != 1) return false;   // includes last -> first
    }
    return true;
}
int main() {
    bool ok = true;
    if (!valid(2, Solution().grayCode(2))) { ok = false; cout << "FAIL 89 ex1\n"; }
    if (Solution().grayCode(2) != vector<int>{0,1,3,2}) { ok = false; cout << "FAIL 89 ex1 exact\n"; }
    if (Solution().grayCode(1) != vector<int>{0,1}) { ok = false; cout << "FAIL 89 ex2\n"; }
    for (int n = 1; n <= 16; n++) if (!valid(n, Solution().grayCode(n))) { ok = false; cout << "FAIL 89 n=" << n << "\n"; }
    cout << (ok ? "OK 89" : "FAIL 89") << "\n";
}
