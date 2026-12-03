// LC 2212 Maximum Points in an Archery Competition
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> maximumBobPoints(int numArrows, vector<int>& aliceArrows) {
        int best = -1, bestMask = 0;
        // mask = set of sections Bob wins; winning section i costs aliceArrows[i] + 1 arrows
        for (int mask = 0; mask < (1 << 12); mask++) {
            int used = 0, score = 0;
            for (int i = 0; i < 12; i++)
                if (mask >> i & 1) used += aliceArrows[i] + 1, score += i;
            if (used <= numArrows && score > best) best = score, bestMask = mask;
        }
        vector<int> bob(12, 0);
        int left = numArrows;
        for (int i = 0; i < 12; i++)
            if (bestMask >> i & 1) bob[i] = aliceArrows[i] + 1, left -= bob[i];
        bob[0] += left;                                // dump spare arrows anywhere (section 0 is worth nothing)
        return bob;
    }
};
// ---- tests ----
int score(vector<int>& a, vector<int>& b) { int s = 0; for (int i = 0; i < 12; i++) if (b[i] > a[i]) s += i; return s; }
int main() {
    bool ok = true;
    auto chk = [&](int n, vector<int> a, vector<int> exp) {
        auto b = Solution().maximumBobPoints(n, a);
        int sum = 0; for (int x : b) { sum += x; if (x < 0) ok = false; }
        if (b.size() != 12 || sum != n || score(a, b) != score(a, exp)) ok = false, cout << "FAIL 2212 ex\n";
    };
    chk(9, {1,1,0,1,0,0,2,1,0,1,2,0}, {0,0,0,0,1,1,0,0,1,2,3,1});
    chk(3, {0,0,1,0,0,0,0,0,0,0,0,2}, {0,0,0,0,0,0,0,0,1,1,1,0});
    if (ok) cout << "OK 2212\n";
}
