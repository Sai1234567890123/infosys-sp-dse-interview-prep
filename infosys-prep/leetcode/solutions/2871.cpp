// LC 2871 Split Array Into Maximum Number of Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSubarrays(vector<int>& nums) {
        int cnt = 0, cur = -1;               // -1 = all bits set (empty AND)
        for (int x : nums) {
            cur &= x;
            if (cur == 0) { cnt++; cur = -1; } // close a piece as soon as its AND hits 0
        }
        return max(cnt, 1);                  // no zero piece -> total AND > 0 -> answer 1
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size(); long long bestSum = LLONG_MAX; int bestCnt = 0;
    for (int m = 0; m < (1 << (n - 1)); m++) {
        long long s = 0; int c = 0, cur = -1;
        for (int i = 0; i < n; i++) { cur &= a[i]; if (i == n - 1 || (m >> i & 1)) { s += cur; c++; cur = -1; } }
        if (s < bestSum || (s == bestSum && c > bestCnt)) { bestSum = s; bestCnt = c; }
    }
    return bestCnt;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,0,2,0,1,2}, b = {5,7,1,3};
    ok &= sol.maxSubarrays(a) == 3;
    ok &= sol.maxSubarrays(b) == 1;
    mt19937 rng(5);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> v(n); for (int& x : v) x = rng() % 8;
        if (sol.maxSubarrays(v) != brute(v)) ok = false;
    }
    puts(ok ? "OK 2871" : "FAIL 2871");
}
