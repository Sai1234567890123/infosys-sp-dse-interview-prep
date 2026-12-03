// LC 3490 Count Beautiful Numbers
#include <bits/stdc++.h>
using namespace std;
class Solution {
    string d;
    unordered_map<long long, int> memo;           // only for states with no upper-bound limit
    // count completions from position pos, given digit sum and product so far
    int dfs(int pos, int sum, int prod, bool tight, bool started) {
        if (pos == (int)d.size()) return started && prod % sum == 0;   // product divisible by sum
        long long key = ((long long)prod * 100 + sum) * 16 + pos;
        if (!tight && started) {
            auto it = memo.find(key);
            if (it != memo.end()) return it->second;
        }
        int lim = tight ? d[pos] - '0' : 9, res = 0;
        for (int x = 0; x <= lim; x++) {
            bool t2 = tight && x == lim;
            if (!started && x == 0) res += dfs(pos + 1, 0, 1, t2, false);   // still a leading zero
            else res += dfs(pos + 1, sum + x, prod * x, t2, true);           // prod 0 stays 0 (always beautiful)
        }
        if (!tight && started) memo[key] = res;
        return res;
    }
    int count(int x) {                            // beautiful numbers in [1, x]
        if (x <= 0) return 0;
        d = to_string(x);
        memo.clear();
        return dfs(0, 0, 1, true, false);
    }
public:
    int beautifulNumbers(int l, int r) {
        return count(r) - count(l - 1);
    }
};
// ---- tests ----
bool beautiful(int x) { int s = 0, p = 1; while (x) { s += x % 10; p *= x % 10; x /= 10; } return p % s == 0; }
int main() {
    bool ok = true;
    auto chk = [&](int l, int r, int want, const char* tag) {
        int got = Solution().beautifulNumbers(l, r);
        if (got != want) { ok = false; cout << "FAIL 3490 " << tag << " [" << l << "," << r << "] got " << got << " want " << want << "\n"; }
    };
    chk(10, 20, 2, "ex1");
    chk(1, 15, 10, "ex2");
    mt19937 rng(71);
    for (int it = 0; it < 300 && ok; it++) {
        int l, r;
        if (it < 150) { l = 1 + rng() % 3000; r = l + rng() % 3000; }
        else { l = 1 + rng() % 999000000; r = min(999999999, l + (int)(rng() % 20000)); }
        int want = 0; for (int x = l; x <= r; x++) want += beautiful(x);
        chk(l, r, want, "brute");
    }
    auto t0 = clock();
    Solution().beautifulNumbers(1, 999999999);
    double sec = (double)(clock() - t0) / CLOCKS_PER_SEC;
    if (sec > 2) { ok = false; cout << "FAIL 3490 slow " << sec << "\n"; }
    cout << (ok ? "OK 3490" : "FAIL 3490") << "\n";
}
