// LC 1955 Count Number of Special Subsequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countSpecialSubsequences(vector<int>& nums) {
        const long long MOD = 1e9 + 7;
        // e0: subsequences of form 0+, e1: 0+1+, e2: 0+1+2+ (all ending in the current phase)
        long long e0 = 0, e1 = 0, e2 = 0;
        for (int x : nums) {
            if (x == 0) e0 = (2 * e0 + 1) % MOD;          // skip it, append to any 0+, or start fresh
            else if (x == 1) e1 = (2 * e1 + e0) % MOD;    // skip, append to 0+1+, or first 1 after 0+
            else e2 = (2 * e2 + e1) % MOD;                // skip, append to 0+1+2+, or first 2 after 0+1+
        }
        return (int)e2;
    }
};
// ---- tests ----
long long brute(const vector<int>& a) {
    int n = a.size(); long long c = 0;
    for (int m = 1; m < (1 << n); m++) {
        vector<int> t; for (int i = 0; i < n; i++) if (m >> i & 1) t.push_back(a[i]);
        if (t.front() != 0 || t.back() != 2 || !is_sorted(t.begin(), t.end()) || find(t.begin(), t.end(), 1) == t.end()) continue;
        c++;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{0,1,2,2}; ok &= Solution().countSpecialSubsequences(a) == 3; }
    { vector<int> a{2,2,0,0}; ok &= Solution().countSpecialSubsequences(a) == 0; }
    { vector<int> a{0,1,2,0,1,2}; ok &= Solution().countSpecialSubsequences(a) == 7; }
    mt19937 rng(38);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 14; vector<int> a(n); for (auto& x : a) x = rng() % 3;
        if (Solution().countSpecialSubsequences(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 1955" : "FAIL 1955") << "\n";
}
