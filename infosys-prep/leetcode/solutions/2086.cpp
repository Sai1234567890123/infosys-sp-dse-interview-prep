// LC 2086 Minimum Number of Food Buckets to Feed the Hamsters
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size(), buckets = 0;
        for (int i = 0; i < n; i++) {
            if (hamsters[i] != 'H') continue;
            if (i > 0 && hamsters[i - 1] == 'B') continue;            // already fed from the left
            if (i + 1 < n && hamsters[i + 1] == '.') {                // prefer the right: may also feed i+2
                hamsters[i + 1] = 'B'; buckets++;
            } else if (i > 0 && hamsters[i - 1] == '.') {             // otherwise the left spot
                hamsters[i - 1] = 'B'; buckets++;
            } else return -1;                                         // no empty neighbour
        }
        return buckets;
    }
};
// ---- tests ----
int brute(const string& h) {
    int n = h.size(), best = INT_MAX; vector<int> dots; for (int i = 0; i < n; i++) if (h[i] == '.') dots.push_back(i);
    for (int m = 0; m < (1 << dots.size()); m++) {
        vector<bool> b(n, false); for (size_t k = 0; k < dots.size(); k++) if (m >> k & 1) b[dots[k]] = true;
        bool good = true; for (int i = 0; i < n; i++) if (h[i] == 'H' && !((i > 0 && b[i - 1]) || (i + 1 < n && b[i + 1]))) good = false;
        if (good) best = min(best, __builtin_popcount(m));
    }
    return best == INT_MAX ? -1 : best;
}
int main() {
    bool ok = true;
    ok &= Solution().minimumBuckets("H..H") == 2;
    ok &= Solution().minimumBuckets(".H.H.") == 1;
    ok &= Solution().minimumBuckets(".HHH.") == -1;
    mt19937 rng(139);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; string h(n, '.'); for (auto& c : h) c = rng() % 2 ? 'H' : '.';
        if (Solution().minimumBuckets(h) != brute(h)) ok = false;
    }
    cout << (ok ? "OK 2086" : "FAIL 2086") << "\n";
}
