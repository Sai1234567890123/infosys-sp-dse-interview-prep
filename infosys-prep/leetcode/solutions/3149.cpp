// LC 3149 Find the Minimum Cost Array Permutation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findPermutation(vector<int>& nums) {
        int n = nums.size(), full = (1 << n) - 1;
        const int INF = 1e9;
        // f[mask][last] = min cost still to pay when the elements in mask are placed and 'last' is the latest
        vector<vector<int>> f(1 << n, vector<int>(n, INF));
        for (int last = 0; last < n; last++) f[full][last] = abs(last - nums[0]);   // close the cycle back to perm[0] = 0
        for (int mask = full - 1; mask >= 1; mask--) {
            if (!(mask & 1)) continue;                    // 0 is always placed first
            for (int last = 0; last < n; last++) {
                if (!(mask >> last & 1)) continue;
                int best = INF;
                for (int nx = 0; nx < n; nx++)
                    if (!(mask >> nx & 1)) best = min(best, abs(last - nums[nx]) + f[mask | 1 << nx][nx]);
                f[mask][last] = best;
            }
        }
        // rebuild: at each step take the smallest next element that keeps the optimum
        vector<int> perm{0};
        int mask = 1, last = 0;
        while (mask != full) {
            for (int nx = 0; nx < n; nx++) {
                if (mask >> nx & 1) continue;
                if (abs(last - nums[nx]) + f[mask | 1 << nx][nx] == f[mask][last]) {
                    perm.push_back(nx); mask |= 1 << nx; last = nx; break;
                }
            }
        }
        return perm;
    }
};
// ---- tests ----
vector<int> brute(vector<int> nums) {
    int n = nums.size();
    vector<int> p(n); iota(p.begin(), p.end(), 0);
    vector<int> best; int bs = INT_MAX;
    do {
        int s = 0; for (int i = 0; i < n; i++) s += abs(p[i] - nums[p[(i + 1) % n]]);
        if (s < bs) { bs = s; best = p; }          // lexicographic order: first with min score wins
    } while (next_permutation(p.begin(), p.end()));
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,0,2}; if (Solution().findPermutation(a) != vector<int>{0,1,2}) ok = false; }
    { vector<int> a{0,2,1}; if (Solution().findPermutation(a) != vector<int>{0,2,1}) ok = false; }
    mt19937 rng(11);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 6; vector<int> a(n); iota(a.begin(), a.end(), 0); shuffle(a.begin(), a.end(), rng);
        if (brute(a) != Solution().findPermutation(a)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3149" : "FAIL 3149") << "\n";
}
