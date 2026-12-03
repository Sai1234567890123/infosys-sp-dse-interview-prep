// LC 3288 Length of the Longest Increasing Path
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // longest chain with x and y both strictly increasing
    int lis2d(vector<pair<int,int>>& pts) {
        // sort x ascending, and for equal x put larger y first so two points with the
        // same x can never both be picked by the strict LIS on y
        sort(pts.begin(), pts.end(), [](auto& a, auto& b) {
            return a.first != b.first ? a.first < b.first : a.second > b.second;
        });
        vector<int> tails;                         // tails[len-1] = smallest last y of a chain of length len
        for (auto& p : pts) {
            auto it = lower_bound(tails.begin(), tails.end(), p.second);
            if (it == tails.end()) tails.push_back(p.second);
            else *it = p.second;
        }
        return tails.size();
    }
public:
    int maxPathLength(vector<vector<int>>& coordinates, int k) {
        int kx = coordinates[k][0], ky = coordinates[k][1];
        vector<pair<int,int>> before, after;
        for (auto& c : coordinates) {
            if (c[0] < kx && c[1] < ky) before.push_back({c[0], c[1]});   // can come before point k
            else if (c[0] > kx && c[1] > ky) after.push_back({c[0], c[1]}); // can come after point k
        }
        return lis2d(before) + 1 + lis2d(after);
    }
};
// ---- tests ----
int brute(vector<vector<int>>& c, int k) {   // O(n^2) DP over points sorted by x: longest chain ending / starting
    int n = c.size();
    vector<int> ord(n); iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int a, int b) { return c[a][0] < c[b][0]; });
    vector<int> endAt(n, 1), startAt(n, 1);
    for (int a = 0; a < n; a++) for (int b = 0; b < a; b++) {
        int i = ord[a], j = ord[b];
        if (c[j][0] < c[i][0] && c[j][1] < c[i][1]) endAt[i] = max(endAt[i], endAt[j] + 1);
    }
    for (int a = n - 1; a >= 0; a--) for (int b = n - 1; b > a; b--) {
        int i = ord[a], j = ord[b];
        if (c[j][0] > c[i][0] && c[j][1] > c[i][1]) startAt[i] = max(startAt[i], startAt[j] + 1);
    }
    return endAt[k] + startAt[k] - 1;
}
int main() {
    bool ok = true;
    { vector<vector<int>> c{{3,1},{2,2},{4,1},{0,0},{5,3}}; ok &= Solution().maxPathLength(c, 1) == 3; }
    { vector<vector<int>> c{{2,1},{7,0},{5,6}}; ok &= Solution().maxPathLength(c, 2) == 2; }
    mt19937 rng(13);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12, R = 2 + rng() % 6;
        set<pair<int,int>> s; while ((int)s.size() < n && (int)s.size() < R * R) s.insert({(int)(rng() % R), (int)(rng() % R)});
        vector<vector<int>> c; for (auto& p : s) c.push_back({p.first, p.second});
        shuffle(c.begin(), c.end(), rng);
        int k = rng() % c.size();
        if (Solution().maxPathLength(c, k) != brute(c, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3288" : "FAIL 3288") << "\n";
}
