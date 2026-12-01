// LC 2719 Count of Integers
#include <bits/stdc++.h>
using namespace std;
class Solution {
    const int MOD = 1e9 + 7;
    // count x in [0, num] with lo <= digit_sum(x) <= hi
    int upto(const string& num, int lo, int hi) {
        int n = num.size();
        // memo[pos][sum] for the non-tight case
        vector<vector<int>> memo(n, vector<int>(hi + 1, -1));
        function<int(int,int,bool)> go = [&](int pos, int sum, bool tight) -> int {
            if (sum > hi) return 0;                       // prune: sums only grow
            if (pos == n) return sum >= lo;
            if (!tight && memo[pos][sum] != -1) return memo[pos][sum];
            int lim = tight ? num[pos] - '0' : 9;
            long long r = 0;
            for (int d = 0; d <= lim; d++) r += go(pos + 1, sum + d, tight && d == lim);
            r %= MOD;
            if (!tight) memo[pos][sum] = r;
            return (int)r;
        };
        return go(0, 0, true);
    }
public:
    int count(string num1, string num2, int min_sum, int max_sum) {
        int ds = 0; for (char c : num1) ds += c - '0';
        int fix = (ds >= min_sum && ds <= max_sum);       // num1 itself is excluded by the subtraction
        long long r = (long long)upto(num2, min_sum, max_sum) - upto(num1, min_sum, max_sum) + fix;
        return (int)((r % MOD + MOD) % MOD);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().count("1", "12", 1, 8) == 11;
    ok &= Solution().count("1", "5", 1, 5) == 5;
    mt19937 rng(2719);
    for (int it = 0; it < 300 && ok; it++) {
        int a = 1 + rng() % 3000, b = a + rng() % 3000, lo = 1 + rng() % 20, hi = lo + rng() % 15;
        int e = 0; for (int x = a; x <= b; x++) { int s = 0; for (int y = x; y; y /= 10) s += y % 10; e += s >= lo && s <= hi; }
        if (Solution().count(to_string(a), to_string(b), lo, hi) != e) { ok = false; cout << "FAIL 2719 brute\n"; }
    }
    cout << (ok ? "OK 2719" : "FAIL 2719") << "\n";
}
