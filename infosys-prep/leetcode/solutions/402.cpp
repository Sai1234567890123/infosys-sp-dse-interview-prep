// LC 402 Remove K Digits
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string removeKdigits(string num, int k) {
        string st;                                   // increasing stack of kept digits
        for (char c : num) {
            // a bigger digit before a smaller one should go: removing it lowers that position
            while (k > 0 && !st.empty() && st.back() > c) { st.pop_back(); k--; }
            st.push_back(c);
        }
        while (k > 0 && !st.empty()) { st.pop_back(); k--; }   // still need removals: cut the tail
        size_t p = st.find_first_not_of('0');                  // strip leading zeros
        return p == string::npos ? "0" : st.substr(p);
    }
};
// ---- tests ----
string brute(string s, int k) {
    int n = s.size(); string best;
    for (int m = 0; m < (1 << n); m++) {
        if (__builtin_popcount(m) != n - k) continue;
        string t; for (int i = 0; i < n; i++) if (m >> i & 1) t += s[i];
        size_t p = t.find_first_not_of('0'); t = p == string::npos ? "0" : t.substr(p);
        if (best.empty() || t.size() < best.size() || (t.size() == best.size() && t < best)) best = t;
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().removeKdigits("1432219", 3) == "1219";
    ok &= Solution().removeKdigits("10200", 1) == "200";
    ok &= Solution().removeKdigits("10", 2) == "0";
    mt19937 rng(47);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; string s; for (int i = 0; i < n; i++) s += char('0' + rng() % 4);
        if (s.size() > 1 && s[0] == '0') s[0] = '1';
        int k = 1 + rng() % n;
        if (Solution().removeKdigits(s, k) != brute(s, k)) ok = false;
    }
    cout << (ok ? "OK 402" : "FAIL 402") << "\n";
}
