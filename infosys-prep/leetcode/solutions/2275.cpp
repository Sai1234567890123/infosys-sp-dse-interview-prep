// LC 2275 Largest Combination With Bitwise AND Greater Than Zero
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int largestCombination(vector<int>& candidates) {
        // AND > 0 means some bit is set in every chosen number,
        // so the best group is "all numbers having bit b" for the most popular bit b
        int best = 0;
        for (int b = 0; b < 24; b++) {          // values < 2^24
            int cnt = 0;
            for (int x : candidates) cnt += (x >> b) & 1;
            best = max(best, cnt);
        }
        return best;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size(), best = 0;
    for (int m = 1; m < (1 << n); m++) {
        int v = -1;
        for (int i = 0; i < n; i++) if (m >> i & 1) v &= a[i];
        if (v > 0) best = max(best, __builtin_popcount(m));
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int want, const char* tag) {
        int r = Solution().largestCombination(a);
        if (r != want) { ok = false; cout << "FAIL 2275 " << tag << " got " << r << " want " << want << "\n"; }
    };
    chk({16,17,71,62,12,24,14}, 4, "ex1");
    chk({8,8}, 2, "ex2");
    chk({10000000}, 1, "big");
    mt19937 rng(31);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12;
        vector<int> a(n); for (auto& x : a) x = 1 + rng() % 63;
        chk(a, brute(a), "brute");
    }
    cout << (ok ? "OK 2275" : "FAIL 2275") << "\n";
}
