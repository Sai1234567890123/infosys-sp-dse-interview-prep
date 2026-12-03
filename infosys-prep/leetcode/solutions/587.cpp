// LC 587 Erect the Fence
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // > 0 if o->a->b turns left (counter-clockwise), 0 if collinear
    int cross(const vector<int>& o, const vector<int>& a, const vector<int>& b) {
        return (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0]);
    }
public:
    vector<vector<int>> outerTrees(vector<vector<int>>& trees) {
        int n = trees.size();
        if (n <= 3) return trees;                     // every tree is on the fence
        sort(trees.begin(), trees.end());             // by x, then y
        vector<int> hull;                             // indices; Andrew's monotone chain
        // lower hull left -> right, then upper hull right -> left.
        // Pop only on a strict right turn so collinear boundary trees are kept.
        for (int i = 0; i < n; i++) {
            while (hull.size() >= 2 && cross(trees[hull[hull.size() - 2]], trees[hull.back()], trees[i]) < 0) hull.pop_back();
            hull.push_back(i);
        }
        int lowerSize = hull.size();
        for (int i = n - 2; i >= 0; i--) {
            while ((int)hull.size() > lowerSize && cross(trees[hull[hull.size() - 2]], trees[hull.back()], trees[i]) < 0) hull.pop_back();
            hull.push_back(i);
        }
        // collinear inputs make both passes visit the same points, so remove duplicates
        sort(hull.begin(), hull.end());
        hull.erase(unique(hull.begin(), hull.end()), hull.end());
        vector<vector<int>> res;
        for (int i : hull) res.push_back(trees[i]);
        return res;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<vector<int>> t) {
    int n = t.size(); vector<vector<int>> out;
    for (int i = 0; i < n; i++) {
        bool onFence = (n == 1);
        for (int j = 0; j < n && !onFence; j++) if (j != i) {
            bool allL = true, allR = true;
            for (int k = 0; k < n; k++) {
                long c = (long)(t[j][0] - t[i][0]) * (t[k][1] - t[i][1]) - (long)(t[j][1] - t[i][1]) * (t[k][0] - t[i][0]);
                if (c < 0) allL = false;
                if (c > 0) allR = false;
            }
            if (allL || allR) onFence = true;
        }
        if (onFence) out.push_back(t[i]);
    }
    return out;
}
int main() {
    bool good = true;
    auto check = [&](vector<vector<int>> t, vector<vector<int>> exp) {
        auto got = Solution().outerTrees(t);
        sort(got.begin(), got.end()); sort(exp.begin(), exp.end());
        if (got != exp) { good = false; printf("FAIL 587 got %d exp %d\n", (int)got.size(), (int)exp.size()); }
    };
    check({{1,1},{2,2},{2,0},{2,4},{3,3},{4,2}}, {{1,1},{2,0},{4,2},{3,3},{2,4}});
    check({{1,2},{2,2},{4,2}}, {{4,2},{2,2},{1,2}});
    mt19937 rng(48);
    for (int t = 0; t < 500 && good; t++) {
        int n = 1 + rng() % 12, R = 2 + rng() % 5;
        set<pair<int,int>> pts;
        while ((int)pts.size() < min(n, (R + 1) * (R + 1))) pts.insert({(int)(rng() % (R + 1)), (int)(rng() % (R + 1))});
        vector<vector<int>> v; for (auto [x, y] : pts) v.push_back({x, y});
        shuffle(v.begin(), v.end(), rng);
        check(v, brute(v));
    }
    if (good) puts("OK 587");
}
