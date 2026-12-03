// LC 1894 Find the Student that Will Replace the Chalk
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int chalkReplacer(vector<int>& chalk, int k) {
        long long total = 0;
        for (int c : chalk) total += c;              // chalk used by one full round
        long long rem = k % total;                   // full rounds change nothing
        for (int i = 0; i < (int)chalk.size(); i++) {
            if (rem < chalk[i]) return i;
            rem -= chalk[i];
        }
        return -1;                                   // unreachable: rem < total
    }
};
// ---- tests ----
int brute(vector<int>& c, int k) { for (int i = 0;; i = (i + 1) % c.size()) { if (k < c[i]) return i; k -= c[i]; } }
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {5,1,5}, b = {3,4,1,2};
    ok &= sol.chalkReplacer(a, 22) == 0;
    ok &= sol.chalkReplacer(b, 25) == 1;
    mt19937 rng(1894);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 6 + 1; vector<int> v(n); for (int& x : v) x = rng() % 5 + 1; int k = rng() % 100 + 1;
        if (sol.chalkReplacer(v, k) != brute(v, k)) ok = false;
    }
    puts(ok ? "OK 1894" : "FAIL 1894");
}
