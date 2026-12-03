// LC 1010 Pairs of Songs With Total Durations Divisible by 60
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numPairsDivisibleBy60(vector<int>& time) {
        int cnt[60] = {0};                       // remainders seen so far
        int res = 0;
        for (int t : time) {
            int r = t % 60;
            res += cnt[(60 - r) % 60];           // earlier songs that complete a multiple of 60
            cnt[r]++;
        }
        return res;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {30,20,150,100,40}, b = {60,60,60};
    ok &= sol.numPairsDivisibleBy60(a) == 3;
    ok &= sol.numPairsDivisibleBy60(b) == 3;
    mt19937 rng(71);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 15 + 1; vector<int> v(n); for (int& x : v) x = rng() % 200 + 1;
        int br = 0; for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) br += (v[i] + v[j]) % 60 == 0;
        if (sol.numPairsDivisibleBy60(v) != br) ok = false;
    }
    puts(ok ? "OK 1010" : "FAIL 1010");
}
