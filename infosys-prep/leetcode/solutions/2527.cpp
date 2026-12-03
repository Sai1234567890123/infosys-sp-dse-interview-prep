// LC 2527 Find Xor-Beauty of Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int xorBeauty(vector<int>& nums) {
        // Triples (i,j,k) and (j,i,k) give the same value and cancel unless i == j;
        // then ((a_i | a_i) & a_k) = a_i & a_k, and (i,k)/(k,i) cancel unless i == k.
        // Only (i,i,i) survive, so the answer is the XOR of all elements.
        int x = 0;
        for (int v : nums) x ^= v;
        return x;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    { vector<int> a{1,4}; if (s.xorBeauty(a) != 5) ok = false; }
    { vector<int> a{15,45,20,2,34,35,5,44,32,30}; if (s.xorBeauty(a) != 34) ok = false; }
    mt19937 rng(27);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 7 + 1; vector<int> a(n); for (auto &x : a) x = rng() % 64 + 1;
        int e = 0; for (int i : a) for (int j : a) for (int k : a) e ^= ((i | j) & k);
        if (s.xorBeauty(a) != e) ok = false;
    }
    puts(ok ? "OK 2527" : "FAIL 2527");
}
