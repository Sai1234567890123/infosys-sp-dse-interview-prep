// LC 546 Remove Boxes
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> dp;   // dp[(l*100 + r)*100 + k], 0 = not computed yet
    vector<int> b;
    // best(l, r, k): best score for boxes[l..r] when k extra boxes equal to boxes[l]
    // are already glued to the left of l (waiting to be removed together with it)
    int best(int l, int r, int k) {
        if (l > r) return 0;
        int& res = dp[(l * 100 + r) * 100 + k];
        if (res) return res;
        int l0 = l, k0 = k;
        while (l + 1 <= r && b[l + 1] == b[l]) { l++; k++; }   // absorb equal neighbours
        res = (k + 1) * (k + 1) + best(l + 1, r, 0);           // option 1: remove the group now
        for (int m = l + 1; m <= r; m++)
            if (b[m] == b[l])   // option 2: clear (l, m) first, then join group with b[m]
                res = max(res, best(l + 1, m - 1, 0) + best(m, r, k + 1));
        dp[(l0 * 100 + r) * 100 + k0] = res;
        return res;
    }
public:
    int removeBoxes(vector<int>& boxes) {
        b = boxes;
        dp.assign(100 * 100 * 100, 0);
        return best(0, (int)b.size() - 1, 0);
    }
};
// ---- tests ----
int brute(vector<int> v) {
    if (v.empty()) return 0;
    int res = 0;
    for (size_t i = 0; i < v.size(); ) {
        size_t j = i; while (j < v.size() && v[j] == v[i]) j++;
        int c = j - i; vector<int> w(v.begin(), v.begin() + i); w.insert(w.end(), v.begin() + j, v.end());
        res = max(res, c * c + brute(w)); i = j;
    }
    return res;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>, int>> tc = {{{1,3,2,2,2,3,4,3,1},23},{{1,1,1},9},{{1},1}};
    for (auto& [a, e] : tc) if (Solution().removeBoxes(a) != e) { ok = false; cout << "FAIL 546 ex\n"; }
    mt19937 rng(6);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 8 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 3 + 1;
        auto* s = new Solution(); int got = s->removeBoxes(a); delete s;
        if (got != brute(a)) { ok = false; cout << "FAIL 546 brute\n"; break; }
    }
    if (ok) cout << "OK 546\n";
}
