// LC 3572 Maximize Y-Sum by Picking a Triplet of Distinct X-Values
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSumDistinctTriplet(vector<int>& x, vector<int>& y) {
        unordered_map<int, int> best;                 // x value -> largest y with that x
        for (int i = 0; i < (int)x.size(); i++) best[x[i]] = max(best[x[i]], y[i]);
        if (best.size() < 3) return -1;               // need three different x values
        vector<int> v;
        for (auto& [k, val] : best) v.push_back(val);
        nth_element(v.begin(), v.begin() + 2, v.end(), greater<int>());   // top 3 to the front
        return v[0] + v[1] + v[2];
    }
};
// ---- tests ----
int brute(const vector<int>& x, const vector<int>& y) {
    int n = x.size(), b = -1;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++)
        if (x[i] != x[j] && x[j] != x[k] && x[i] != x[k]) b = max(b, y[i] + y[j] + y[k]);
    return b;
}
int main() {
    bool ok = true;
    { vector<int> x{1,2,1,3,2}, y{5,3,4,6,2}; ok &= Solution().maxSumDistinctTriplet(x, y) == 14; }
    { vector<int> x{1,2,1,2}, y{4,5,6,7}; ok &= Solution().maxSumDistinctTriplet(x, y) == -1; }
    mt19937 rng(25);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 3 + rng() % 8; vector<int> x(n), y(n);
        for (int i = 0; i < n; i++) { x[i] = 1 + rng() % 5; y[i] = 1 + rng() % 20; }
        if (Solution().maxSumDistinctTriplet(x, y) != brute(x, y)) ok = false;
    }
    cout << (ok ? "OK 3572" : "FAIL 3572") << "\n";
}
