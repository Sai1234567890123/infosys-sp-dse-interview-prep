// LC 3185 Count Pairs That Form a Complete Day II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countCompleteDayPairs(vector<int>& hours) {
        long long cnt[24] = {0};                 // cnt[r] = earlier elements with hours % 24 == r
        long long res = 0;
        for (int h : hours) {
            int r = h % 24;
            res += cnt[(24 - r) % 24];           // partner remainder; (24-0)%24 = 0 pairs 0 with 0
            cnt[r]++;
        }
        return res;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {12,12,30,24,24}, b = {72,48,24,3};
    ok &= sol.countCompleteDayPairs(a) == 2;
    ok &= sol.countCompleteDayPairs(b) == 3;
    mt19937 rng(67);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 15 + 1; vector<int> v(n); for (int& x : v) x = rng() % 100 + 1;
        long long br = 0; for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) br += (v[i] + v[j]) % 24 == 0;
        if (sol.countCompleteDayPairs(v) != br) ok = false;
    }
    puts(ok ? "OK 3185" : "FAIL 3185");
}
