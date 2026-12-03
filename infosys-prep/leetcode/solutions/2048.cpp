// LC 2048 Next Greater Numerically Balanced Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
    bool balanced(int x) {
        int cnt[10] = {0};
        for (; x > 0; x /= 10) cnt[x % 10]++;
        for (int d = 0; d < 10; d++)
            if (cnt[d] != 0 && cnt[d] != d) return false;   // digit d must appear exactly d times
        return true;
    }
public:
    int nextBeautifulNumber(int n) {
        // n <= 10^6 and 1224444 is balanced, so the scan stays short
        for (int x = n + 1;; x++)
            if (balanced(x)) return x;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<pair<int,int>> tests = {{1, 22}, {1000, 1333}, {3000, 3133}, {0, 1}, {1000000, 1224444}};
    for (auto [n, exp] : tests) {
        int got = Solution().nextBeautifulNumber(n);
        if (got != exp) { ok = false; cout << "FAIL 2048 n=" << n << " got " << got << " exp " << exp << "\n"; }
    }
    // cross-check: build every balanced number <= 1224444 from digit multisets
    set<int> all;
    for (int mask = 1; mask < (1 << 7); mask++) {
        string s;
        for (int d = 1; d <= 7; d++) if (mask >> (d - 1) & 1) s += string(d, char('0' + d));
        if (s.size() > 7) continue;
        sort(s.begin(), s.end());
        do { all.insert(stoi(s)); } while (next_permutation(s.begin(), s.end()));
    }
    mt19937 rng(2048);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 1000001;
        int exp = *all.upper_bound(n), got = Solution().nextBeautifulNumber(n);
        if (got != exp) { ok = false; cout << "FAIL 2048 random n=" << n << " got " << got << " exp " << exp << "\n"; }
    }
    if (ok) cout << "OK 2048\n";
}
