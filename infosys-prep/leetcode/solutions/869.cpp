// LC 869 Reordered Power of 2
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // digit signature: sorted digits, so two numbers are reorderings of each other iff signatures match
    string sig(long long x) { string s = to_string(x); sort(s.begin(), s.end()); return s; }
public:
    bool reorderedPowerOf2(int n) {
        string target = sig(n);
        for (int k = 0; k < 31; k++)           // 2^0 .. 2^30 cover every value up to 10^9
            if (sig(1LL << k) == target) return true;
        return false;
    }
};
// ---- tests ----
bool brute(int n) {
    string s = to_string(n); sort(s.begin(), s.end());
    do {
        if (s[0] == '0') continue;
        long long v = stoll(s);
        if ((v & (v - 1)) == 0) return true;
    } while (next_permutation(s.begin(), s.end()));
    return false;
}
int main() {
    bool ok = true;
    ok &= Solution().reorderedPowerOf2(1) == true;
    ok &= Solution().reorderedPowerOf2(10) == false;
    mt19937 rng(869);
    for (int it = 0; it < 500 && ok; it++) {
        int n = (it < 250) ? 1 + rng() % 100000 : (int)((1LL << (rng() % 30)));   // mix random and true cases
        if (it >= 250) { string s = to_string(n); shuffle(s.begin(), s.end(), rng); if (s[0] == '0') continue; n = stoi(s); }
        if (Solution().reorderedPowerOf2(n) != brute(n)) { ok = false; cout << "FAIL 869 brute " << n << "\n"; }
    }
    cout << (ok ? "OK 869" : "FAIL 869") << "\n";
}
