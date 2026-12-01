// LC 1465 Maximum Area of a Piece of Cake After Horizontal and Vertical Cuts
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // largest gap between consecutive cuts, counting the cake edges 0 and len
    static long long maxGap(vector<int> cuts, int len) {
        sort(cuts.begin(), cuts.end());
        long long g = max(cuts[0], len - cuts.back());
        for (int i = 1; i < (int)cuts.size(); i++) g = max<long long>(g, cuts[i] - cuts[i - 1]);
        return g;
    }
public:
    int maxArea(int h, int w, vector<int>& horizontalCuts, vector<int>& verticalCuts) {
        // every horizontal strip meets every vertical strip, so the best piece = tallest strip x widest strip
        return (int)(maxGap(horizontalCuts, h) * maxGap(verticalCuts, w) % 1000000007LL);
    }
};
// ---- tests ----
long long brute(int h, int w, vector<int> hc, vector<int> vc) {
    hc.push_back(0); hc.push_back(h); vc.push_back(0); vc.push_back(w);
    sort(hc.begin(), hc.end()); sort(vc.begin(), vc.end()); long long best = 0;
    for (size_t i = 1; i < hc.size(); i++) for (size_t j = 1; j < vc.size(); j++) best = max(best, (long long)(hc[i] - hc[i - 1]) * (vc[j] - vc[j - 1]));
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,4}, b{1,3}; ok &= Solution().maxArea(5, 4, a, b) == 4; }
    { vector<int> a{3,1}, b{1}; ok &= Solution().maxArea(5, 4, a, b) == 6; }
    { vector<int> a{3}, b{3}; ok &= Solution().maxArea(5, 4, a, b) == 9; }
    { vector<int> a{1}, b{1}; ok &= Solution().maxArea(1000000000, 1000000000, a, b) == (int)((999999999LL * 999999999LL) % 1000000007LL); }
    mt19937 rng(113);
    for (int it = 0; it < 400 && ok; it++) {
        int h = 2 + rng() % 15, w = 2 + rng() % 15; set<int> hs, vs;
        int nh = 1 + rng() % (h - 1), nv = 1 + rng() % (w - 1);
        while ((int)hs.size() < nh) hs.insert(1 + rng() % (h - 1));
        while ((int)vs.size() < nv) vs.insert(1 + rng() % (w - 1));
        vector<int> a(hs.begin(), hs.end()), b(vs.begin(), vs.end()); shuffle(a.begin(), a.end(), rng);
        if (Solution().maxArea(h, w, a, b) != brute(h, w, a, b)) ok = false;
    }
    cout << (ok ? "OK 1465" : "FAIL 1465") << "\n";
}
