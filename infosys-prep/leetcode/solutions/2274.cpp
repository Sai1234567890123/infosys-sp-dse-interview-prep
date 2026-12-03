// LC 2274 Maximum Consecutive Floors Without Special Floors
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxConsecutive(int bottom, int top, vector<int>& special) {
        sort(special.begin(), special.end());
        int n = special.size();
        int best = max(special[0] - bottom, top - special[n - 1]);   // gaps at both ends
        for (int i = 1; i < n; i++)
            best = max(best, special[i] - special[i - 1] - 1);         // gap between neighbours
        return best;
    }
};
// ---- tests ----
int brute(int b, int t, vector<int> sp) {
    set<int> s(sp.begin(), sp.end()); int best = 0, cur = 0;
    for (int f = b; f <= t; f++) { if (s.count(f)) cur = 0; else best = max(best, ++cur); }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> s{4,6}; ok &= Solution().maxConsecutive(2, 9, s) == 3; }
    { vector<int> s{7,6,8}; ok &= Solution().maxConsecutive(6, 8, s) == 0; }
    mt19937 rng(2274);
    for (int it = 0; it < 500 && ok; it++) {
        int b = 1 + rng() % 10, t = b + rng() % 15; vector<int> all;
        for (int f = b; f <= t; f++) all.push_back(f);
        shuffle(all.begin(), all.end(), rng); int k = 1 + rng() % all.size();
        vector<int> sp(all.begin(), all.begin() + k), sp2 = sp;
        if (Solution().maxConsecutive(b, t, sp) != brute(b, t, sp2)) ok = false;
    }
    cout << (ok ? "OK 2274" : "FAIL 2274") << endl;
}
