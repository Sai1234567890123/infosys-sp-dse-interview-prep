// LC 1569 Number of Ways to Reorder Array to Get Same BST
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const int MOD = 1e9 + 7;
    vector<vector<long long>> C;                      // Pascal's triangle mod MOD
    // number of orderings of v (root first) that build the same BST
    long long ways(const vector<int>& v) {
        if (v.size() <= 2) return 1;
        vector<int> L, R;
        for (size_t i = 1; i < v.size(); i++) (v[i] < v[0] ? L : R).push_back(v[i]);  // keep relative order
        // interleave the left and right sequences freely: C(|L|+|R|, |L|) ways
        return C[L.size() + R.size()][L.size()] * ways(L) % MOD * ways(R) % MOD;
    }
public:
    int numOfWays(vector<int>& nums) {
        int n = nums.size();
        C.assign(n + 1, vector<long long>(n + 1, 0));
        for (int i = 0; i <= n; i++) {
            C[i][0] = 1;
            for (int j = 1; j <= i; j++) C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD;
        }
        return (ways(nums) - 1 + MOD) % MOD;          // exclude the original order
    }
};
// ---- tests ----
string shape(const vector<int>& v) {   // BST shape as parent of each value
    int n = v.size(); vector<int> L(n + 1, 0), R(n + 1, 0);
    for (int i = 1; i < n; i++) { int c = v[0]; while (true) { if (v[i] < c) { if (!L[c]) { L[c] = v[i]; break; } c = L[c]; } else { if (!R[c]) { R[c] = v[i]; break; } c = R[c]; } } }
    string s; for (int i = 1; i <= n; i++) s += to_string(L[i]) + "," + to_string(R[i]) + ";"; return s;
}
int brute(vector<int> v) {
    string t = shape(v); sort(v.begin(), v.end()); int c = 0;
    do { if (shape(v) == t) c++; } while (next_permutation(v.begin(), v.end()));
    return c - 1;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{2,1,3},{3,4,5,1,2},{1,2,3}}; vector<int> out = {1,5,0};
    for (int i = 0; i < 3; i++) if (Solution().numOfWays(in[i]) != out[i]) { ok = false; cout << "FAIL 1569 ex" << i + 1 << "\n"; }
    mt19937 rng(1569);
    for (int it = 0; it < 200 && ok; it++) {
        int n = rng() % 7 + 1; vector<int> v(n); iota(v.begin(), v.end(), 1); shuffle(v.begin(), v.end(), rng);
        if (Solution().numOfWays(v) != brute(v)) { ok = false; cout << "FAIL 1569 brute\n"; }
    }
    if (ok) cout << "OK 1569\n";
}
