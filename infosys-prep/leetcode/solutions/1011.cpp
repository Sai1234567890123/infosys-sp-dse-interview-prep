// LC 1011 Capacity To Ship Packages Within D Days
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // days needed with capacity cap, loading greedily in order
    int daysNeeded(const vector<int>& w, int cap) {
        int days = 1, load = 0;
        for (int x : w) {
            if (load + x > cap) { days++; load = 0; } // start a new day
            load += x;
        }
        return days;
    }
public:
    int shipWithinDays(vector<int>& weights, int days) {
        int lo = *max_element(weights.begin(), weights.end());   // must fit the heaviest package
        int hi = accumulate(weights.begin(), weights.end(), 0);  // everything in one day
        while (lo < hi) {                                        // smallest cap that works
            int mid = lo + (hi - lo) / 2;
            if (daysNeeded(weights, mid) <= days) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
int brute(vector<int>& w, int d) {
    for (int cap = 1;; cap++) {
        if (cap < *max_element(w.begin(), w.end())) continue;
        int days = 1, load = 0; for (int x : w) { if (load + x > cap) { days++; load = 0; } load += x; }
        if (days <= d) return cap;
    }
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,2,3,4,5,6,7,8,9,10},{3,2,2,4,1,4},{1,2,3,1,1}}; vector<int> d = {5,3,4}, out = {15,6,3};
    for (int i = 0; i < 3; i++) if (Solution().shipWithinDays(in[i], d[i]) != out[i]) { ok = false; cout << "FAIL 1011 ex" << i + 1 << "\n"; }
    mt19937 rng(15);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 10 + 1, dd = rng() % n + 1; vector<int> w(n); for (auto& x : w) x = rng() % 10 + 1;
        if (Solution().shipWithinDays(w, dd) != brute(w, dd)) { ok = false; cout << "FAIL 1011 brute\n"; }
    }
    if (ok) cout << "OK 1011\n";
}
