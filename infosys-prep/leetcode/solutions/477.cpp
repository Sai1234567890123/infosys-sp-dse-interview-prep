// LC 477 Total Hamming Distance
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int totalHammingDistance(vector<int>& nums) {
        int n = nums.size(), res = 0;
        for (int b = 0; b < 31; b++) {
            int c = 0;
            for (int x : nums) c += (x >> b) & 1;   // how many have bit b set
            res += c * (n - c);                     // each (set, unset) pair differs here
        }
        return res;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {4,14,2}, b = {4,14,4};
    ok &= sol.totalHammingDistance(a) == 6;
    ok &= sol.totalHammingDistance(b) == 4;
    mt19937 rng(14);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> v(n); for (int& x : v) x = rng() % 1000000001;
        int br = 0; for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) br += __builtin_popcount(v[i] ^ v[j]);
        if (sol.totalHammingDistance(v) != br) ok = false;
    }
    puts(ok ? "OK 477" : "FAIL 477");
}
