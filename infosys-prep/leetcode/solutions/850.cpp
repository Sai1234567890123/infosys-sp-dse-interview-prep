// LC 850 Rectangle Area II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int rectangleArea(vector<vector<int>>& rectangles) {
        // coordinate compression: the distinct x and y edges cut the plane into at most 400 x 400 cells
        vector<int> xs, ys;
        for (auto &r : rectangles) { xs.push_back(r[0]); xs.push_back(r[2]); ys.push_back(r[1]); ys.push_back(r[3]); }
        sort(xs.begin(), xs.end()); xs.erase(unique(xs.begin(), xs.end()), xs.end());
        sort(ys.begin(), ys.end()); ys.erase(unique(ys.begin(), ys.end()), ys.end());
        int X = xs.size(), Y = ys.size();
        vector<vector<char>> cov(X, vector<char>(Y, 0));   // cov[i][j]: cell [xs[i],xs[i+1]) x [ys[j],ys[j+1]) covered
        for (auto &r : rectangles) {
            int a = lower_bound(xs.begin(), xs.end(), r[0]) - xs.begin();
            int b = lower_bound(xs.begin(), xs.end(), r[2]) - xs.begin();
            int c = lower_bound(ys.begin(), ys.end(), r[1]) - ys.begin();
            int d = lower_bound(ys.begin(), ys.end(), r[3]) - ys.begin();
            for (int i = a; i < b; i++) for (int j = c; j < d; j++) cov[i][j] = 1;
        }
        const long long MOD = 1e9 + 7;
        long long area = 0;
        for (int i = 0; i + 1 < X; i++)
            for (int j = 0; j + 1 < Y; j++)
                if (cov[i][j]) area = (area + (long long)(xs[i + 1] - xs[i]) * (ys[j + 1] - ys[j])) % MOD;   // real cell size
        return area;
    }
};
// ---- tests ----
int brute(vector<vector<int>> &rs) {
    set<pair<int,int>> s;
    for (auto &r : rs) for (int x = r[0]; x < r[2]; x++) for (int y = r[1]; y < r[3]; y++) s.insert({x, y});
    return s.size();
}
int main() {
    bool ok = true;
    { vector<vector<int>> r{{0,0,2,2},{1,0,2,3},{1,0,3,1}}; ok &= Solution().rectangleArea(r) == 6; }
    { vector<vector<int>> r{{0,0,1000000000,1000000000}}; ok &= Solution().rectangleArea(r) == 49; }
    mt19937 rng(850);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 6; vector<vector<int>> r(n);
        for (auto &v : r) { int x = rng() % 10, y = rng() % 10; v = {x, y, x + 1 + (int)(rng() % 5), y + 1 + (int)(rng() % 5)}; }
        if (Solution().rectangleArea(r) != brute(r)) { ok = false; cout << "FAIL 850 brute\n"; }
    }
    cout << (ok ? "OK 850" : "FAIL 850") << "\n";
}
