// LC 1187 Make Array Strictly Increasing
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int makeArrayIncreasing(vector<int>& arr1, vector<int>& arr2) {
        sort(arr2.begin(), arr2.end());
        arr2.erase(unique(arr2.begin(), arr2.end()), arr2.end());
        // dp: last value of the processed prefix -> fewest replacements to get it
        map<int, int> dp{{INT_MIN, 0}};
        for (int a : arr1) {
            map<int, int> nd;
            for (auto [prev, ops] : dp) {
                if (a > prev) {                                    // keep a
                    auto it = nd.find(a);
                    if (it == nd.end() || it->second > ops) nd[a] = ops;
                }
                auto j = upper_bound(arr2.begin(), arr2.end(), prev);   // smallest arr2 value > prev is best
                if (j != arr2.end()) {
                    auto it = nd.find(*j);
                    if (it == nd.end() || it->second > ops + 1) nd[*j] = ops + 1;
                }
            }
            if (nd.empty()) return -1;
            dp.swap(nd);
        }
        int best = INT_MAX;
        for (auto& [v, ops] : dp) best = min(best, ops);
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& a, vector<int>& b) {   // every element: keep or replace by any b value
    int n = a.size(), m = b.size(), total = 1, best = INT_MAX;
    for (int i = 0; i < n; i++) total *= (m + 1);
    for (int code = 0; code < total; code++) {
        int c = code, ops = 0; long long prev = LLONG_MIN; bool good = true;
        for (int i = 0; i < n; i++) { int ch = c % (m + 1); c /= (m + 1); long long v = ch == m ? a[i] : b[ch]; if (ch < m) ops++;
            if (v <= prev) { good = false; break; } prev = v; }
        if (good) best = min(best, ops);
    }
    return best == INT_MAX ? -1 : best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,5,3,6,7}, b{1,3,2,4}; ok &= Solution().makeArrayIncreasing(a, b) == 1; }
    { vector<int> a{1,5,3,6,7}, b{4,3,1}; ok &= Solution().makeArrayIncreasing(a, b) == 2; }
    { vector<int> a{1,5,3,6,7}, b{1,6,3,3}; ok &= Solution().makeArrayIncreasing(a, b) == -1; }
    mt19937 rng(103);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 5, m = 1 + rng() % 4; vector<int> a(n), b(m);
        for (auto& x : a) x = rng() % 8;
        for (auto& x : b) x = rng() % 8;
        vector<int> a2 = a, b2 = b;
        if (Solution().makeArrayIncreasing(a2, b2) != brute(a, b)) ok = false;
    }
    cout << (ok ? "OK 1187" : "FAIL 1187") << "\n";
}
