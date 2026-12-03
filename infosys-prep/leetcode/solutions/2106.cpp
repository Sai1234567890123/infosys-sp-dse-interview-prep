// LC 2106 Maximum Fruits Harvested After at Most K Steps
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxTotalFruits(vector<vector<int>>& fruits, int startPos, int k) {
        int n = fruits.size(), best = 0, sum = 0;
        // cost to cover [L, R] from startPos: go to the nearer end first, then sweep to the other
        auto cost = [&](int L, int R) {
            return (R - L) + min(abs(startPos - L), abs(R - startPos));
        };
        // sliding window over fruit positions; window [i, j] must contain a coverable range
        for (int i = 0, j = 0; j < n; j++) {
            sum += fruits[j][1];
            while (i <= j && cost(fruits[i][0], fruits[j][0]) > k) sum -= fruits[i++][1];   // shrink from left
            best = max(best, sum);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& f, int s, int k) {
    int best = 0;
    for (int L = s - k; L <= s; L++) for (int R = s; R <= s + k; R++) {
        if ((R - L) + min(s - L, R - s) > k) continue;
        int sum = 0; for (auto& p : f) if (p[0] >= L && p[0] <= R) sum += p[1];
        best = max(best, sum);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> f{{2,8},{6,3},{8,6}}; if (Solution().maxTotalFruits(f, 5, 4) != 9) { ok = false; cout << "FAIL 2106 ex1\n"; } }
    { vector<vector<int>> f{{0,9},{4,1},{5,7},{6,2},{7,4},{10,9}}; if (Solution().maxTotalFruits(f, 5, 4) != 14) { ok = false; cout << "FAIL 2106 ex2\n"; } }
    { vector<vector<int>> f{{0,3},{6,4},{8,5}}; if (Solution().maxTotalFruits(f, 3, 2) != 0) { ok = false; cout << "FAIL 2106 ex3\n"; } }
    mt19937 rng(23);
    for (int t = 0; t < 300; t++) {
        set<int> ps; int n = rng() % 8 + 1; while ((int)ps.size() < n) ps.insert(rng() % 25);
        vector<vector<int>> f; for (int p : ps) f.push_back({p, (int)(rng() % 10 + 1)});
        int s = rng() % 25, k = rng() % 15;
        if (Solution().maxTotalFruits(f, s, k) != brute(f, s, k)) { ok = false; cout << "FAIL 2106 brute\n"; break; }
    }
    if (ok) cout << "OK 2106\n";
}
