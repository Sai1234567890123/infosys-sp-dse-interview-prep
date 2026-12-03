// LC 2938 Separate Black and White Balls
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumSteps(string s) {
        long long steps = 0, ones = 0;     // ones = black balls seen so far (to the left)
        for (char c : s) {
            if (c == '1') ones++;
            else steps += ones;            // this white ball must pass every black ball on its left
        }
        return steps;
    }
};
// ---- tests ----
long long brute(string s) {               // bubble sort, counting adjacent swaps
    long long cnt = 0; bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i + 1 < (int)s.size(); i++)
            if (s[i] == '1' && s[i + 1] == '0') { swap(s[i], s[i + 1]); cnt++; changed = true; }
    }
    return cnt;
}
int main() {
    bool ok = true;
    ok &= Solution().minimumSteps("101") == 1;
    ok &= Solution().minimumSteps("100") == 2;
    ok &= Solution().minimumSteps("0111") == 0;
    mt19937 rng(7);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; string s(n, '0');
        for (auto &c : s) c = '0' + rng() % 2;
        if (Solution().minimumSteps(s) != brute(s)) { ok = false; cout << "FAIL 2938 " << s << "\n"; }
    }
    cout << (ok ? "OK 2938" : "FAIL 2938") << "\n";
}
