// LC 3397 Maximum Number of Distinct Elements After Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxDistinctElements(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        long long prev = LLONG_MIN / 2;                 // last value assigned
        int cnt = 0;
        for (int x : nums) {
            long long want = max(prev + 1, (long long)x - k);   // smallest free value this element can reach
            if (want <= (long long)x + k) { prev = want; cnt++; }  // fits in [x-k, x+k]
        }
        return cnt;
    }
};
// ---- tests ----
int brute(vector<int> a, int k) {   // try every combination of shifts
    int n = a.size(), best = 0; vector<int> d(n, -k);
    while (true) {
        set<int> s; for (int i = 0; i < n; i++) s.insert(a[i] + d[i]); best = max(best, (int)s.size());
        int i = 0; while (i < n && d[i] == k) d[i++] = -k; if (i == n) break; d[i]++;
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,2,3,3,4}; ok &= Solution().maxDistinctElements(a, 2) == 6; }
    { vector<int> a{4,4,4,4}; ok &= Solution().maxDistinctElements(a, 1) == 3; }
    mt19937 rng(3397);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 5, k = rng() % 3; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 5;
        vector<int> b = a;
        if (Solution().maxDistinctElements(a, k) != brute(b, k)) ok = false;
    }
    cout << (ok ? "OK 3397" : "FAIL 3397") << endl;
}
