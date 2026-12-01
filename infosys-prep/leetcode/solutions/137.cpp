// LC 137 Single Number II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        // bit-count mod 3 kept in two masks: ones = bits seen 1 (mod 3) times, twos = 2 times
        int ones = 0, twos = 0;
        for (int x : nums) {
            ones = (ones ^ x) & ~twos;   // add x to ones unless that bit is already in twos
            twos = (twos ^ x) & ~ones;   // move bits to twos; a third occurrence clears both
        }
        return ones;                     // bits of the number seen once
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{2,2,3,2}; ok &= Solution().singleNumber(a) == 3; }
    { vector<int> a{0,1,0,1,0,1,99}; ok &= Solution().singleNumber(a) == 99; }
    mt19937 rng(18);
    for (int t = 0; t < 300 && ok; t++) {
        set<int> s; int m = rng() % 5; while ((int)s.size() < m + 1) s.insert((int)rng());
        vector<int> v(s.begin(), s.end()); int single = v[0]; vector<int> a{single};
        for (int i = 1; i < (int)v.size(); i++) for (int r = 0; r < 3; r++) a.push_back(v[i]);
        shuffle(a.begin(), a.end(), rng); ok &= Solution().singleNumber(a) == single;
    }
    { vector<int> a{INT_MIN, -5, -5, -5}; ok &= Solution().singleNumber(a) == INT_MIN; }
    puts(ok ? "OK 137" : "FAIL 137");
}
