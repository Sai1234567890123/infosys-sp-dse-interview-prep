// LC 3179 Find the N-th Value After K Seconds
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int valueAfterKSeconds(int n, int k) {
        const int MOD = 1e9 + 7;
        vector<int> a(n, 1);
        for (int t = 0; t < k; t++)                       // one second = take prefix sums in place
            for (int i = 1; i < n; i++) a[i] = (a[i] + a[i - 1]) % MOD;
        return a[n - 1];                                  // equals C(n-1+k, k)
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.valueAfterKSeconds(4, 5) == 56;
    ok &= sol.valueAfterKSeconds(5, 3) == 35;
    ok &= sol.valueAfterKSeconds(1, 1000) == 1;
    // compare with the closed form C(n-1+k, k) via Pascal's triangle
    vector<vector<long long>> C(60, vector<long long>(60, 0));
    for (int i = 0; i < 60; i++) { C[i][0] = 1; for (int j = 1; j <= i; j++) C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % 1000000007; }
    for (int n = 1; n <= 25; n++) for (int k = 1; k <= 25; k++) if (sol.valueAfterKSeconds(n, k) != C[n - 1 + k][k]) ok = false;
    puts(ok ? "OK 3179" : "FAIL 3179");
}
