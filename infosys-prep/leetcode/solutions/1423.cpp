// LC 1423 Maximum Points You Can Obtain from Cards
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxScore(vector<int>& cardPoints, int k) {
        int n = cardPoints.size();
        int cur = 0;
        for (int i = 0; i < k; i++) cur += cardPoints[i];   // take all k from the left
        int best = cur;
        // move one card at a time from the left end to the right end
        for (int i = 1; i <= k; i++) {
            cur += cardPoints[n - i] - cardPoints[k - i];
            best = max(best, cur);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& a, int k) {
    int n = a.size(), best = 0;
    for (int l = 0; l <= k; l++) { int s = 0; for (int i = 0; i < l; i++) s += a[i]; for (int i = 0; i < k - l; i++) s += a[n-1-i]; best = max(best, s); }
    return best;
}
int main() {
    bool ok = true;
    vector<tuple<vector<int>,int,int>> ex = {{{1,2,3,4,5,6,1},3,12},{{2,2,2},2,4},{{9,7,7,9,7,7,9},7,55}};
    for (auto& [v, k, e] : ex) if (Solution().maxScore(v, k) != e) { ok = false; printf("FAIL 1423 example\n"); }
    mt19937 rng(3);
    for (int it = 0; it < 500; it++) {
        int n = rng() % 10 + 1, k = rng() % n + 1; vector<int> v(n); for (auto& x : v) x = rng() % 20 + 1;
        if (Solution().maxScore(v, k) != brute(v, k)) { ok = false; printf("FAIL 1423 brute\n"); break; }
    }
    if (ok) printf("OK 1423\n");
}
