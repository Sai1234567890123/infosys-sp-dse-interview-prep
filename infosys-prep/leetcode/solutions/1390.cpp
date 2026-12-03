// LC 1390 Four Divisors
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int sumFourDivisors(vector<int>& nums) {
        int total = 0;
        for (int x : nums) {
            int cnt = 0, sum = 0;
            for (int d = 1; d * d <= x && cnt <= 4; d++) {   // divisors come in pairs (d, x/d)
                if (x % d) continue;
                cnt++; sum += d;
                if (d != x / d) { cnt++; sum += x / d; }       // don't count a square root twice
            }
            if (cnt == 4) total += sum;
        }
        return total;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int t = 0;
    for (int x : a) { int c = 0, s = 0; for (int d = 1; d <= x; d++) if (x % d == 0) { c++; s += d; } if (c == 4) t += s; }
    return t;
}
int main() {
    bool ok = true;
    { vector<int> a{21,4,7}; ok &= Solution().sumFourDivisors(a) == 32; }
    { vector<int> a{21,21}; ok &= Solution().sumFourDivisors(a) == 64; }
    { vector<int> a{1,2,3,4,5}; ok &= Solution().sumFourDivisors(a) == 0; }
    mt19937 rng(59);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 6; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 3000;
        if (Solution().sumFourDivisors(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 1390" : "FAIL 1390") << "\n";
}
