// LC 2501 Longest Square Streak in an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestSquareStreak(vector<int>& nums) {
        unordered_set<long long> have(nums.begin(), nums.end());
        int best = 0;
        for (long long x : have) {
            int len = 0;
            long long v = x;
            while (have.count(v)) {          // follow x, x^2, x^4, ... while present
                len++;
                v = v * v;                   // v <= 10^5 here, so v*v <= 10^10 fits in long long
            }
            best = max(best, len);
        }
        return best >= 2 ? best : -1;        // a streak needs at least 2 numbers
    }
};
// ---- tests ----
int brute(vector<int> a) {
    int n = a.size(), best = -1;
    for (int mask = 1; mask < (1 << n); mask++) {
        vector<long long> s;
        for (int i = 0; i < n; i++) if (mask >> i & 1) s.push_back(a[i]);
        if (s.size() < 2) continue;
        sort(s.begin(), s.end());
        bool good = true;
        for (int i = 1; i < (int)s.size(); i++) if (s[i] != s[i - 1] * s[i - 1]) good = false;
        if (good) best = max(best, (int)s.size());
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{4,3,6,16,8,2}; ok &= Solution().longestSquareStreak(a) == 3; }
    { vector<int> a{2,3,5,6,7}; ok &= Solution().longestSquareStreak(a) == -1; }
    mt19937 rng(2501);
    vector<int> pool{2,3,4,5,9,16,25,81,256,625,6561,65536};
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 9; vector<int> a(n);
        for (auto &x : a) x = (rng() % 3) ? pool[rng() % pool.size()] : 2 + rng() % 100000;
        if (Solution().longestSquareStreak(a) != brute(a)) { ok = false; cout << "FAIL 2501 brute\n"; }
    }
    cout << (ok ? "OK 2501" : "FAIL 2501") << "\n";
}
