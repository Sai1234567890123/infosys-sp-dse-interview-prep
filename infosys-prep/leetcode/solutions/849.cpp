// LC 849 Maximize Distance to Closest Person
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxDistToClosest(vector<int>& seats) {
        int n = seats.size(), last = -1, best = 0;
        for (int i = 0; i < n; i++) {
            if (!seats[i]) continue;
            if (last == -1) best = i;                       // leading empty seats: sit at seat 0
            else best = max(best, (i - last) / 2);          // gap between two people: sit in the middle
            last = i;
        }
        return max(best, n - 1 - last);                     // trailing empty seats: sit at the end
    }
};
// ---- tests ----
int brute(vector<int>& s) {
    int n = s.size(), best = 0;
    for (int i = 0; i < n; i++) if (!s[i]) { int d = INT_MAX; for (int j = 0; j < n; j++) if (s[j]) d = min(d, abs(i - j)); best = max(best, d); }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> s{1,0,0,0,1,0,1}; ok &= Solution().maxDistToClosest(s) == 2; }
    { vector<int> s{1,0,0,0}; ok &= Solution().maxDistToClosest(s) == 3; }
    { vector<int> s{0,1}; ok &= Solution().maxDistToClosest(s) == 1; }
    if (!ok) cout << "FAIL 849 examples\n";
    mt19937 rng(849);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 12; vector<int> s(n); for (auto& x : s) x = rng() % 3 == 0;
        int p = rng() % n, e = (p + 1 + rng() % (n - 1)) % n; s[p] = 1; s[e] = 0;   // at least one person and one empty seat
        if (Solution().maxDistToClosest(s) != brute(s)) { ok = false; cout << "FAIL 849 brute\n"; }
    }
    cout << (ok ? "OK 849" : "FAIL 849") << "\n";
}
