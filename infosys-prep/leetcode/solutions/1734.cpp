// LC 1734 Decode XORed Permutation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> decode(vector<int>& encoded) {
        int n = encoded.size() + 1;
        int all = 0;
        for (int v = 1; v <= n; v++) all ^= v;          // XOR of the whole permutation
        int rest = 0;
        for (int i = 1; i < n - 1; i += 2) rest ^= encoded[i]; // perm[1]^perm[2]^...^perm[n-1] (n odd)
        vector<int> perm(n);
        perm[0] = all ^ rest;
        for (int i = 0; i + 1 < n; i++) perm[i + 1] = perm[i] ^ encoded[i];
        return perm;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> e, vector<int> p) { if (Solution().decode(e) != p) ok = false, cout << "FAIL 1734 ex\n"; };
    chk({3,1}, {1,2,3}); chk({6,5,4,6}, {2,4,1,5,3});
    mt19937 rng(12);
    for (int t = 0; t < 300; t++) {
        int n = 2*(rng()%10)+3; vector<int> p(n); iota(p.begin(), p.end(), 1); shuffle(p.begin(), p.end(), rng);
        vector<int> e(n-1); for (int i = 0; i+1 < n; i++) e[i] = p[i]^p[i+1];
        if (Solution().decode(e) != p) { ok = false; cout << "FAIL 1734 rand\n"; break; }
    }
    if (ok) cout << "OK 1734\n";
}
