// LC 1921 Eliminate Maximum Number of Monsters
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int eliminateMaximum(vector<int>& dist, vector<int>& speed) {
        int n = dist.size();
        vector<int> arrive(n);                       // first whole minute at which monster i has arrived
        for (int i = 0; i < n; i++) arrive[i] = (dist[i] + speed[i] - 1) / speed[i];   // ceil
        sort(arrive.begin(), arrive.end());          // shoot the earliest arrivals first
        for (int t = 0; t < n; t++)
            if (arrive[t] <= t) return t;            // the t-th shot (at minute t) is too late
        return n;
    }
};
// ---- tests ----
int brute(vector<int> d, vector<int> s) {
    int n = d.size(), best = 0; vector<int> p(n); iota(p.begin(), p.end(), 0);
    do {
        int c = 0;
        for (int t = 0; t < n; t++) {
            bool lost = false;   // at minute t, has any alive monster reached the city? (d - s*t <= 0)
            for (int j = t; j < n; j++) if ((long long)d[p[j]] - (long long)s[p[j]] * t <= 0) lost = true;
            if (lost) break;
            c++;
        }
        best = max(best, c);
    } while (next_permutation(p.begin(), p.end()));
    return best;
}
int main() {
    bool ok = true;
    { vector<int> d{1,3,4}, s{1,1,1}; ok &= Solution().eliminateMaximum(d, s) == 3; }
    { vector<int> d{1,1,2,3}, s{1,1,1,1}; ok &= Solution().eliminateMaximum(d, s) == 1; }
    { vector<int> d{3,2,4}, s{5,3,2}; ok &= Solution().eliminateMaximum(d, s) == 1; }
    mt19937 rng(97);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; vector<int> d(n), s(n);
        for (int i = 0; i < n; i++) { d[i] = 1 + rng() % 12; s[i] = 1 + rng() % 4; }
        if (Solution().eliminateMaximum(d, s) != brute(d, s)) ok = false;
    }
    cout << (ok ? "OK 1921" : "FAIL 1921") << "\n";
}
