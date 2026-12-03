// LC 1338 Reduce Array Size to The Half
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSetSize(vector<int>& arr) {
        unordered_map<int, int> freq;
        for (int x : arr) freq[x]++;
        vector<int> f;
        for (auto& [v, c] : freq) f.push_back(c);
        sort(f.rbegin(), f.rend());                  // most frequent values first
        int removed = 0, picks = 0, n = arr.size();
        for (int c : f) {
            removed += c; picks++;
            if (2 * removed >= n) break;             // at least half removed
        }
        return picks;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    vector<int> vals(a.begin(), a.end()); sort(vals.begin(), vals.end()); vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = vals.size(), best = m;
    for (int mask = 0; mask < (1 << m); mask++) {
        int rem = 0; for (int x : a) if (mask >> (lower_bound(vals.begin(), vals.end(), x) - vals.begin()) & 1) rem++;
        if (2 * rem >= (int)a.size()) best = min(best, __builtin_popcount(mask));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{3,3,3,3,5,5,5,2,2,7}; ok &= Solution().minSetSize(a) == 2; }
    { vector<int> a{7,7,7,7,7,7}; ok &= Solution().minSetSize(a) == 1; }
    mt19937 rng(27);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 * (1 + rng() % 6); vector<int> a(n); for (auto& x : a) x = 1 + rng() % 7;
        if (Solution().minSetSize(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 1338" : "FAIL 1338") << "\n";
}
