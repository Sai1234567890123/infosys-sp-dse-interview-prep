// LC 2438 Range Product Queries of Powers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> productQueries(int n, vector<vector<int>>& queries) {
        const long long MOD = 1e9 + 7;
        vector<long long> powers;                 // set bits of n, smallest first (at most 30)
        for (int b = 0; b < 31; b++) if (n >> b & 1) powers.push_back(1LL << b);
        int m = powers.size();
        vector<vector<long long>> prod(m, vector<long long>(m));  // prod[i][j] = product of powers[i..j]
        for (int i = 0; i < m; i++) {
            long long p = 1;
            for (int j = i; j < m; j++) { p = p * powers[j] % MOD; prod[i][j] = p; }
        }
        vector<int> ans;
        for (auto& q : queries) ans.push_back((int)prod[q[0]][q[1]]);
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> q{{0,1},{2,2},{0,3}}; ok &= Solution().productQueries(15,q) == vector<int>{2,4,64}; }
    { vector<vector<int>> q{{0,0}}; ok &= Solution().productQueries(2,q) == vector<int>{2}; }
    { // all bits set: product of 2^0..2^29 = 2^435 mod p
      vector<vector<int>> q{{0,29}}; long long e = 1; for (int i = 0; i < 435; i++) e = e * 2 % 1000000007; ok &= Solution().productQueries((1 << 30) - 1, q) == vector<int>{(int)e}; }
    puts(ok ? "OK 2438" : "FAIL 2438");
}
