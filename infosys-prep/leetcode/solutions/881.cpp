// LC 881 Boats to Save People
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numRescueBoats(vector<int>& people, int limit) {
        sort(people.begin(), people.end());
        int i = 0, j = (int)people.size() - 1, boats = 0;
        while (i <= j) {
            if (people[i] + people[j] <= limit) i++;   // lightest rides with heaviest if possible
            j--;                                       // heaviest always leaves
            boats++;
        }
        return boats;
    }
};
// ---- tests ----
int brute(vector<int> p, int lim) {
    // DP over subsets: f[mask] = min boats to carry mask
    int n = p.size(); vector<int> f(1 << n, 1e9); f[0] = 0;
    for (int m = 0; m < (1 << n); m++) if (f[m] < 1e9) {
        int i = 0; while (i < n && (m >> i & 1)) i++; if (i == n) continue;
        f[m | 1 << i] = min(f[m | 1 << i], f[m] + 1);
        for (int j = i + 1; j < n; j++) if (!(m >> j & 1) && p[i] + p[j] <= lim) f[m | 1 << i | 1 << j] = min(f[m | 1 << i | 1 << j], f[m] + 1);
    }
    return f[(1 << n) - 1];
}
int main() {
    bool ok = true;
    { vector<int> a{1,2}; ok &= Solution().numRescueBoats(a, 3) == 1; }
    { vector<int> a{3,2,2,1}; ok &= Solution().numRescueBoats(a, 3) == 3; }
    { vector<int> a{3,5,3,4}; ok &= Solution().numRescueBoats(a, 5) == 4; }
    mt19937 rng(881);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 9, lim = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = 1 + rng() % lim;
        int exp = brute(a, lim); if (Solution().numRescueBoats(a, lim) != exp) ok = false;
    }
    cout << (ok ? "OK 881" : "FAIL 881") << "\n";
}
