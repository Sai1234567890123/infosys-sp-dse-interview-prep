// LC 3357 Minimize the Maximum Adjacent Element Difference
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minDifference(vector<int>& nums) {
        int n = nums.size();
        long long base = 0;                       // differences between two known neighbours are fixed
        long long mn = LLONG_MAX, mx = LLONG_MIN; // smallest / largest known value next to a -1
        for (int i = 0; i + 1 < n; i++) {
            if (nums[i] != -1 && nums[i + 1] != -1) base = max(base, (long long)abs(nums[i] - nums[i + 1]));
            else if (nums[i] != -1 || nums[i + 1] != -1) {
                long long v = nums[i] != -1 ? nums[i] : nums[i + 1];
                mn = min(mn, v); mx = max(mx, v);
            }
        }
        if (mn == LLONG_MAX) return base;         // no -1 next to a number (none at all, or all -1)
        // collect each maximal run of -1s with its known neighbours (-1 if missing) and length
        struct Seg { long long a, b; int len; };
        vector<Seg> segs;
        for (int i = 0; i < n; ) {
            if (nums[i] != -1) { i++; continue; }
            int j = i; while (j < n && nums[j] == -1) j++;
            segs.push_back({i > 0 ? nums[i - 1] : -1, j < n ? nums[j] : -1, j - i});
            i = j;
        }
        // check(d): the smallest neighbour must be within d of x or y, so take x = mn + d (as high as
        // possible); symmetrically y = mx - d. Then every run must be fillable.
        auto check = [&](long long d) {
            long long x = mn + d, y = mx - d;
            auto near = [&](long long e, long long v) { return e == -1 || llabs(e - v) <= d; };
            for (auto& s : segs) {
                if (near(s.a, x) && near(s.b, x)) continue;              // fill the run with x only
                if (near(s.a, y) && near(s.b, y)) continue;              // or with y only
                // length >= 2: x...x y...y (or reversed), which also needs |x - y| <= d
                if (s.len >= 2 && llabs(x - y) <= d &&
                    ((near(s.a, x) && near(s.b, y)) || (near(s.a, y) && near(s.b, x)))) continue;
                return false;
            }
            return true;
        };
        long long lo = base - 1, hi = mx;         // check(hi) holds: x = mn + mx is within mx of all
        while (hi - lo > 1) {                     // check is monotone in d; answer >= base
            long long mid = (lo + hi) / 2;
            if (mid >= base && check(mid)) hi = mid; else lo = mid;
        }
        return (int)max(hi, base);
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(); vector<int> miss; for (int i = 0; i < n; i++) if (a[i] == -1) miss.push_back(i);
    int best = INT_MAX;
    for (int x = 1; x <= 9; x++) for (int y = x; y <= 9; y++)
        for (int m = 0; m < (1 << miss.size()); m++) {
            vector<int> b = a; for (size_t t = 0; t < miss.size(); t++) b[miss[t]] = (m >> t & 1) ? y : x;
            int w = 0; for (int i = 0; i + 1 < n; i++) w = max(w, abs(b[i] - b[i + 1]));
            best = min(best, w);
        }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,2,-1,10,8},{-1,-1,-1},{-1,10,-1,8}}; vector<int> out = {4,0,1};
    for (int i = 0; i < 3; i++) if (Solution().minDifference(in[i]) != out[i]) { ok = false; cout << "FAIL 3357 ex" << i + 1 << "\n"; }
    mt19937 rng(39);
    for (int t = 0; t < 2000 && ok; t++) {
        int n = rng() % 7 + 2; vector<int> a(n); for (auto& x : a) x = rng() % 3 == 0 ? -1 : (int)(rng() % 9 + 1);
        int got = Solution().minDifference(a), exp = brute(a);
        if (got != exp) { ok = false; cout << "FAIL 3357 brute got " << got << " exp " << exp << " :"; for (int x : a) cout << " " << x; cout << "\n"; }
    }
    if (ok) cout << "OK 3357\n";
}
