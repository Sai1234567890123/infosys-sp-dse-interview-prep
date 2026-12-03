// LC 475 Heaters
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findRadius(vector<int>& houses, vector<int>& heaters) {
        sort(heaters.begin(), heaters.end());
        int radius = 0;
        for (int h : houses) {
            // nearest heater is either the first one at or after h, or the one just before it
            auto it = lower_bound(heaters.begin(), heaters.end(), h);
            int best = INT_MAX;
            if (it != heaters.end()) best = *it - h;
            if (it != heaters.begin()) best = min(best, h - *prev(it));
            radius = max(radius, best);          // the worst-served house decides the radius
        }
        return radius;
    }
};
// ---- tests ----
int brute(vector<int> houses, vector<int> heaters) {
    int r = 0;
    for (int h : houses) { int b = INT_MAX; for (int t : heaters) b = min(b, abs(h - t)); r = max(r, b); }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3}, b{2}; ok &= Solution().findRadius(a, b) == 1; }
    { vector<int> a{1,2,3,4}, b{1,4}; ok &= Solution().findRadius(a, b) == 1; }
    { vector<int> a{1,5}, b{2}; ok &= Solution().findRadius(a, b) == 3; }
    mt19937 rng(475);
    for (int it = 0; it < 500 && ok; it++) {
        vector<int> a(1 + rng() % 8), b(1 + rng() % 5);
        for (auto &x : a) x = 1 + rng() % 30;
        for (auto &x : b) x = 1 + rng() % 30;
        vector<int> c = b;
        if (Solution().findRadius(a, c) != brute(a, b)) { ok = false; cout << "FAIL 475 brute\n"; }
    }
    cout << (ok ? "OK 475" : "FAIL 475") << "\n";
}
