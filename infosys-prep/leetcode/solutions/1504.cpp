// LC 1504 Count Submatrices With All Ones
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numSubmat(vector<vector<int>>& mat) {
        int m = mat.size(), n = mat[0].size(), total = 0;
        vector<int> h(n, 0);                       // h[j] = consecutive ones ending at this row in column j
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) h[j] = mat[i][j] ? h[j] + 1 : 0;
            // cnt[j] = submatrices whose bottom-right corner is (i, j)
            vector<int> cnt(n, 0);
            stack<int> st;                         // increasing heights
            for (int j = 0; j < n; j++) {
                while (!st.empty() && h[st.top()] >= h[j]) st.pop();
                int p = st.empty() ? -1 : st.top(); // nearest column to the left with smaller height
                // columns p+1..j are limited by h[j]; before that, reuse cnt[p]
                cnt[j] = h[j] * (j - p) + (p >= 0 ? cnt[p] : 0);
                st.push(j);
                total += cnt[j];
            }
        }
        return total;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& a) {
    int m = a.size(), n = a[0].size(), c = 0;
    for (int r1 = 0; r1 < m; r1++) for (int r2 = r1; r2 < m; r2++) for (int c1 = 0; c1 < n; c1++) for (int c2 = c1; c2 < n; c2++) {
        bool ok = true;
        for (int i = r1; i <= r2 && ok; i++) for (int j = c1; j <= c2; j++) if (!a[i][j]) { ok = false; break; }
        c += ok;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{1,0,1},{1,1,0},{1,1,0}}; ok &= Solution().numSubmat(a) == 13; }
    { vector<vector<int>> a{{0,1,1,0},{0,1,1,1},{1,1,1,0}}; ok &= Solution().numSubmat(a) == 24; }
    if (!ok) cout << "FAIL 1504 examples\n";
    mt19937 rng(1504);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5; vector<vector<int>> a(m, vector<int>(n));
        for (auto& r : a) for (auto& x : r) x = rng() % 4 != 0;
        if (Solution().numSubmat(a) != brute(a)) { ok = false; cout << "FAIL 1504 brute\n"; }
    }
    cout << (ok ? "OK 1504" : "FAIL 1504") << "\n";
}
