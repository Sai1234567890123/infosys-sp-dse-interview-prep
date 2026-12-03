// LC 835 Image Overlap
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int largestOverlap(vector<vector<int>>& img1, vector<vector<int>>& img2) {
        int n = img1.size();
        vector<pair<int,int>> a, b;                          // positions of the 1s
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                if (img1[i][j]) a.push_back({i, j});
                if (img2[i][j]) b.push_back({i, j});
            }
        // Each pair (1 in img1, 1 in img2) votes for the shift that would put one on the other.
        vector<vector<int>> votes(2 * n, vector<int>(2 * n, 0));
        int best = 0;
        for (auto [i1, j1] : a)
            for (auto [i2, j2] : b) {
                int &v = votes[i2 - i1 + n][j2 - j1 + n];    // offset by n to keep indices non-negative
                best = max(best, ++v);
            }
        return best;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& A, vector<vector<int>>& B) {
    int n = A.size(), best = 0;
    for (int dr = -n + 1; dr < n; dr++) for (int dc = -n + 1; dc < n; dc++) {
        int c = 0;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) { int r = i + dr, s = j + dc; if (r >= 0 && r < n && s >= 0 && s < n && A[i][j] && B[r][s]) c++; }
        best = max(best, c);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{1,1,0},{0,1,0},{0,1,0}}, b{{0,0,0},{0,1,1},{0,0,1}}; ok &= Solution().largestOverlap(a, b) == 3; }
    { vector<vector<int>> a{{1}}, b{{1}}; ok &= Solution().largestOverlap(a, b) == 1; }
    { vector<vector<int>> a{{0}}, b{{0}}; ok &= Solution().largestOverlap(a, b) == 0; }
    mt19937 rng(27);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; vector<vector<int>> a(n, vector<int>(n)), b(n, vector<int>(n));
        for (auto &r : a) for (auto &x : r) x = rng() % 2;
        for (auto &r : b) for (auto &x : r) x = rng() % 2;
        if (Solution().largestOverlap(a, b) != brute(a, b)) ok = false;
    }
    cout << (ok ? "OK 835" : "FAIL 835") << "\n";
}
