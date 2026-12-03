// LC 1375 Number of Times Binary String Is Prefix-Aligned
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numTimesAllBlue(vector<int>& flips) {
        int mx = 0, count = 0;
        for (int i = 0; i < (int)flips.size(); i++) {
            mx = max(mx, flips[i]);       // largest position flipped so far
            if (mx == i + 1) count++;     // i+1 distinct positions, all <= i+1 -> exactly the prefix
        }
        return count;
    }
};
// ---- tests ----
int brute(vector<int>& f) {
    int n = f.size(), c = 0; vector<int> b(n + 1, 0);
    for (int i = 0; i < n; i++) { b[f[i]] = 1; bool ok = true; for (int j = 1; j <= n; j++) if (b[j] != (j <= i + 1)) ok = false; c += ok; }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> f{3,2,4,1,5}; ok &= Solution().numTimesAllBlue(f) == 2; }
    { vector<int> f{4,1,2,3}; ok &= Solution().numTimesAllBlue(f) == 1; }
    if (!ok) cout << "FAIL 1375 examples\n";
    mt19937 rng(1375);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> f(n); iota(f.begin(), f.end(), 1); shuffle(f.begin(), f.end(), rng);
        if (Solution().numTimesAllBlue(f) != brute(f)) { ok = false; cout << "FAIL 1375 brute\n"; }
    }
    cout << (ok ? "OK 1375" : "FAIL 1375") << "\n";
}
