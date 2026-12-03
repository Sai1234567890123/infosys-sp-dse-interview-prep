// LC 2555 Maximize Win From Two Segments
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximizeWin(vector<int>& prizePositions, int k) {
        int n = prizePositions.size(), ans = 0;
        vector<int> best(n + 1, 0);                  // best[i] = most prizes one segment gets among indices < i
        for (int l = 0, r = 0; r < n; r++) {
            while (prizePositions[r] - prizePositions[l] > k) l++;   // window [l, r] fits in length k
            int cur = r - l + 1;
            ans = max(ans, cur + best[l]);           // second segment lies completely left of l
            best[r + 1] = max(best[r], cur);
        }
        return ans;
    }
};
// ---- tests ----
int brute(const vector<int>& p, int k) {
    int best = 0;
    for (int a : p) for (int b : p) {                // WLOG each segment starts at some prize
        int c = 0; for (int x : p) if ((x >= a && x <= a + k) || (x >= b && x <= b + k)) c++;
        best = max(best, c);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> p{1,1,2,2,3,3,5}; ok &= Solution().maximizeWin(p, 2) == 7; }
    { vector<int> p{1,2,3,4}; ok &= Solution().maximizeWin(p, 0) == 2; }
    if (!ok) { cout << "FAIL 2555 examples\n"; return 0; }
    mt19937 rng(23);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 12, k = rng() % 6; vector<int> p(n); for (auto& x : p) x = 1 + rng() % 20;
        sort(p.begin(), p.end());
        if (Solution().maximizeWin(p, k) != brute(p, k)) { cout << "FAIL 2555 brute\n"; return 0; }
    }
    cout << "OK 2555\n";
}
