// LC 1552 Magnetic Force Between Two Balls
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxDistance(vector<int>& position, int m) {
        sort(position.begin(), position.end());
        // can we place m balls with every gap >= d? place greedily from the left
        auto ok = [&](int d) {
            int cnt = 1, last = position[0];
            for (size_t i = 1; i < position.size(); i++)
                if (position[i] - last >= d) { cnt++; last = position[i]; }
            return cnt >= m;
        };
        int lo = 1, hi = (position.back() - position[0]) / (m - 1);
        while (lo < hi) {                       // largest feasible d
            int mid = lo + (hi - lo + 1) / 2;
            if (ok(mid)) lo = mid; else hi = mid - 1;
        }
        return lo;
    }
};
// ---- tests ----
int brute(vector<int> p, int m) {
    sort(p.begin(), p.end()); int n = p.size(), best = 0;
    for (int mask = 0; mask < (1 << n); mask++) if (__builtin_popcount(mask) == m) {
        int last = -1, mn = INT_MAX;
        for (int i = 0; i < n; i++) if (mask >> i & 1) { if (last >= 0) mn = min(mn, p[i] - last); last = p[i]; }
        best = max(best, mn);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4,7}; if (Solution().maxDistance(a, 3) != 3) { ok = false; cout << "FAIL 1552 ex1\n"; } }
    { vector<int> a{5,4,3,2,1,1000000000}; if (Solution().maxDistance(a, 2) != 999999999) { ok = false; cout << "FAIL 1552 ex2\n"; } }
    mt19937 rng(16);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 8 + 2, m = rng() % (n - 1) + 2; set<int> s; while ((int)s.size() < n) s.insert(rng() % 50 + 1);
        vector<int> a(s.begin(), s.end()); shuffle(a.begin(), a.end(), rng);
        vector<int> b = a;
        if (Solution().maxDistance(b, m) != brute(a, m)) { ok = false; cout << "FAIL 1552 brute\n"; break; }
    }
    if (ok) cout << "OK 1552\n";
}
