// LC 1090 Largest Values From Labels
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int largestValsFromLabels(vector<int>& values, vector<int>& labels, int numWanted, int useLimit) {
        int n = values.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return values[a] > values[b]; });  // largest first
        unordered_map<int, int> used;            // label -> how many taken
        int sum = 0, taken = 0;
        for (int i : idx) {
            if (taken == numWanted) break;
            if (used[labels[i]] < useLimit) {    // label still has room
                used[labels[i]]++;
                sum += values[i];
                taken++;
            }
        }
        return sum;
    }
};
// ---- tests ----
int brute(vector<int>& v, vector<int>& l, int w, int u) {
    int n = v.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) {
        if (__builtin_popcount(m) > w) continue;
        map<int, int> c; int s = 0; bool good = true;
        for (int i = 0; i < n; i++) if (m >> i & 1) { if (++c[l[i]] > u) good = false; s += v[i]; }
        if (good) best = max(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> v{5,4,3,2,1}, l{1,1,2,2,3}; ok &= Solution().largestValsFromLabels(v, l, 3, 1) == 9; }
    { vector<int> v{5,4,3,2,1}, l{1,3,3,3,2}; ok &= Solution().largestValsFromLabels(v, l, 3, 2) == 12; }
    { vector<int> v{9,8,8,7,6}, l{0,0,0,1,1}; ok &= Solution().largestValsFromLabels(v, l, 3, 1) == 16; }
    mt19937 rng(1090);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 9; vector<int> v(n), l(n); for (int i = 0; i < n; i++) v[i] = rng() % 10, l[i] = rng() % 3;
        int w = 1 + rng() % n, u = 1 + rng() % n;
        int exp = brute(v, l, w, u); if (Solution().largestValsFromLabels(v, l, w, u) != exp) ok = false;
    }
    cout << (ok ? "OK 1090" : "FAIL 1090") << "\n";
}
