// LC 3363 Find the Maximum Number of Fruits Collected
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // Best total for the child starting at (0, n-1) moving to (i+1, j-1), (i+1, j) or (i+1, j+1),
    // kept strictly above the diagonal (the diagonal is already emptied by the first child).
    int upperChild(vector<vector<int>>& f) {
        int n = f.size();
        const int NEG = INT_MIN / 2;
        vector<int> prev(n, NEG), cur(n);
        prev[n-1] = f[0][n-1];
        for (int i = 1; i < n - 1; i++) {
            fill(cur.begin(), cur.end(), NEG);
            // cells that can be reached from the start and can still reach (n-1, n-1): j >= n-1-i, j > i
            for (int j = max(i + 1, n - 1 - i); j < n; j++) {
                int best = prev[j];
                if (j > 0) best = max(best, prev[j-1]);
                if (j + 1 < n) best = max(best, prev[j+1]);
                if (best > NEG) cur[j] = best + f[i][j];
            }
            swap(prev, cur);
        }
        return prev[n-1];                                   // at (n-2, n-1); the last step goes onto the diagonal
    }
public:
    int maxCollectedFruits(vector<vector<int>>& fruits) {
        int n = fruits.size(), total = 0;
        for (int i = 0; i < n; i++) total += fruits[i][i];   // child at (0,0) has only the diagonal path
        vector<vector<int>> t(n, vector<int>(n));            // the bottom-left child is the top-right one on the transpose
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) t[i][j] = fruits[j][i];
        return total + upperChild(fruits) + upperChild(t);
    }
};
// ---- tests ----
void paths(int n, int i, int j, int di1, int dj1, int di2, int dj2, int di3, int dj3, int steps, vector<pair<int,int>>& cur, vector<vector<pair<int,int>>>& out) {
    if (i < 0 || j < 0 || i >= n || j >= n) return;
    cur.push_back({i, j});
    if (steps == 0) { if (i == n - 1 && j == n - 1) out.push_back(cur); }
    else { paths(n, i + di1, j + dj1, di1, dj1, di2, dj2, di3, dj3, steps - 1, cur, out); paths(n, i + di2, j + dj2, di1, dj1, di2, dj2, di3, dj3, steps - 1, cur, out); paths(n, i + di3, j + dj3, di1, dj1, di2, dj2, di3, dj3, steps - 1, cur, out); }
    cur.pop_back();
}
int brute(vector<vector<int>>& f) {
    int n = f.size(); vector<pair<int,int>> cur; vector<vector<pair<int,int>>> A, B, C;
    paths(n, 0, 0, 1, 1, 1, 0, 0, 1, n - 1, cur, A);
    paths(n, 0, n - 1, 1, -1, 1, 0, 1, 1, n - 1, cur, B);
    paths(n, n - 1, 0, -1, 1, 0, 1, 1, 1, n - 1, cur, C);
    int best = 0;
    for (auto &a : A) for (auto &b : B) for (auto &c : C) {
        set<pair<int,int>> s(a.begin(), a.end()); s.insert(b.begin(), b.end()); s.insert(c.begin(), c.end());
        int sum = 0; for (auto [i, j] : s) sum += f[i][j]; best = max(best, sum);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> f{{1,2,3,4},{5,6,8,7},{9,10,11,12},{13,14,15,16}}; ok &= Solution().maxCollectedFruits(f) == 100; }
    { vector<vector<int>> f{{1,1},{1,1}}; ok &= Solution().maxCollectedFruits(f) == 4; }
    mt19937 rng(29);
    for (int it = 0; it < 200 && ok; it++) {
        int n = 2 + rng() % 4; vector<vector<int>> f(n, vector<int>(n)); for (auto &r : f) for (auto &x : r) x = rng() % 10;
        if (Solution().maxCollectedFruits(f) != brute(f)) ok = false;
    }
    cout << (ok ? "OK 3363" : "FAIL 3363") << "\n";
}
