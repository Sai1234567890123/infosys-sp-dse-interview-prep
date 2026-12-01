// LC 1835 Find XOR Sum of All Pairs Bitwise AND
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int getXORSum(vector<int>& arr1, vector<int>& arr2) {
        // AND distributes over XOR: XOR_{i,j} (a_i & b_j) = (XOR a_i) & (XOR b_j)
        int x1 = 0, x2 = 0;
        for (int a : arr1) x1 ^= a;
        for (int b : arr2) x2 ^= b;
        return x1 & x2;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,2,3}, b = {6,5}, c = {12}, d = {4};
    ok &= sol.getXORSum(a, b) == 0;
    ok &= sol.getXORSum(c, d) == 4;
    mt19937 rng(45);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 8 + 1, m = rng() % 8 + 1; vector<int> x(n), y(m);
        for (int& v : x) v = rng() % 1000000001;
        for (int& v : y) v = rng() % 1000000001;
        int br = 0; for (int p : x) for (int q : y) br ^= p & q;
        if (sol.getXORSum(x, y) != br) ok = false;
    }
    puts(ok ? "OK 1835" : "FAIL 1835");
}
