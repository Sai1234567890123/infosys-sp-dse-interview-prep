// LC 1738 Find Kth Largest XOR Coordinate Value
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int kthLargestValue(vector<vector<int>>& matrix, int k) {
        int m = matrix.size(), n = matrix[0].size();
        vector<vector<int>> P(m + 1, vector<int>(n + 1, 0));   // P[i][j] = XOR of the top-left i x j block
        vector<int> vals; vals.reserve(m * n);
        for (int i = 1; i <= m; i++)
            for (int j = 1; j <= n; j++) {
                // inclusion-exclusion with XOR: the overlap P[i-1][j-1] is counted twice and cancels
                P[i][j] = P[i - 1][j] ^ P[i][j - 1] ^ P[i - 1][j - 1] ^ matrix[i - 1][j - 1];
                vals.push_back(P[i][j]);
            }
        nth_element(vals.begin(), vals.begin() + (k - 1), vals.end(), greater<int>());  // average O(mn)
        return vals[k - 1];
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& a, int k) {
    vector<int> v; int m = a.size(), n = a[0].size();
    for (int x = 0; x < m; x++) for (int y = 0; y < n; y++) {
        int s = 0; for (int i = 0; i <= x; i++) for (int j = 0; j <= y; j++) s ^= a[i][j];
        v.push_back(s);
    }
    sort(v.rbegin(), v.rend()); return v[k - 1];
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{5,2},{1,6}}; ok &= Solution().kthLargestValue(a, 1) == 7; }
    { vector<vector<int>> a{{5,2},{1,6}}; ok &= Solution().kthLargestValue(a, 2) == 5; }
    { vector<vector<int>> a{{5,2},{1,6}}; ok &= Solution().kthLargestValue(a, 3) == 4; }
    if (!ok) { cout << "FAIL 1738 examples\n"; return 0; }
    mt19937 rng(29);
    for (int it = 0; it < 400; it++) {
        int m = 1 + rng() % 4, n = 1 + rng() % 4; vector<vector<int>> a(m, vector<int>(n));
        for (auto& r : a) for (auto& x : r) x = rng() % 16;
        int k = 1 + rng() % (m * n);
        if (Solution().kthLargestValue(a, k) != brute(a, k)) { ok = false; break; }
    }
    cout << (ok ? "OK 1738" : "FAIL 1738 brute") << "\n";
}
