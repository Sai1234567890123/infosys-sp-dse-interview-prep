// LC 3077 Maximum Strength of K Disjoint Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumStrength(vector<int>& nums, int k) {
        const long long NEG = LLONG_MIN / 4;
        // open[j]: best value where the j-th subarray ends exactly at the current index
        // done[j]: best value with j subarrays all finished at or before the current index
        vector<long long> open(k + 1, NEG), done(k + 1, NEG);
        done[0] = 0;
        for (int x : nums) {
            for (int j = k; j >= 1; j--) {             // backwards so done[j-1] is still the old value
                long long w = (long long)(k - j + 1) * (j % 2 ? 1 : -1); // weight of subarray j
                long long best = max(open[j], done[j - 1]); // extend subarray j or start it here
                if (best == NEG) continue;
                open[j] = best + w * x;
                done[j] = max(done[j], open[j]);
            }
        }
        return done[k];
    }
};
// ---- tests ----
long long brute(vector<int>& a, int k) {
    int n = a.size(); long long best = LLONG_MIN;
    function<void(int,int,long long)> rec = [&](int pos, int j, long long val) {
        if (j == k) { best = max(best, val); return; }
        for (int l = pos; l < n; l++) { long long s = 0; for (int r = l; r < n; r++) { s += a[r];
            long long w = (long long)(k - j) * (j % 2 ? -1 : 1); rec(r + 1, j + 1, val + w * s); } }
    };
    rec(0, 0, 0); return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int k, long long e) { if (Solution().maximumStrength(a, k) != e) ok = false, cout << "FAIL 3077 ex\n"; };
    chk({1,2,3,-1,2}, 3, 22); chk({12,-2,-2,-2,-2}, 5, 64); chk({-1,-2,-3}, 1, -1);
    mt19937 rng(24);
    for (int t = 0; t < 300; t++) {
        int n = rng()%7+1; int k = 2*(rng()%((n+1)/2))+1; vector<int> a(n); for (auto& x : a) x = (int)(rng()%21) - 10;
        if (Solution().maximumStrength(a, k) != brute(a, k)) { ok = false; cout << "FAIL 3077 brute\n"; break; }
    }
    if (ok) cout << "OK 3077\n";
}
