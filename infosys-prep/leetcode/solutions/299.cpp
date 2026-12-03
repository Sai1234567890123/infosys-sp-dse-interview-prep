// LC 299 Bulls and Cows
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string getHint(string secret, string guess) {
        int bulls = 0, cows = 0, cs[10] = {0}, cg[10] = {0};
        for (int i = 0; i < (int)secret.size(); i++) {
            if (secret[i] == guess[i]) bulls++;            // right digit, right place
            else { cs[secret[i] - '0']++; cg[guess[i] - '0']++; }   // leftovers can still be cows
        }
        for (int d = 0; d < 10; d++) cows += min(cs[d], cg[d]);   // each leftover digit matches at most min times
        return to_string(bulls) + "A" + to_string(cows) + "B";
    }
};
// ---- tests ----
string brute(const string& s, const string& g) {
    int n = s.size(), b = 0, c = 0; vector<bool> us(n), ug(n);
    for (int i = 0; i < n; i++) if (s[i] == g[i]) { b++; us[i] = ug[i] = true; }
    for (int i = 0; i < n; i++) if (!ug[i]) for (int j = 0; j < n; j++) if (!us[j] && s[j] == g[i]) { us[j] = true; c++; break; }
    return to_string(b) + "A" + to_string(c) + "B";
}
int main() {
    bool ok = true;
    ok &= Solution().getHint("1807", "7810") == "1A3B";
    ok &= Solution().getHint("1123", "0111") == "1A1B";
    mt19937 rng(17);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8; string s(n, '0'), g(n, '0');
        for (auto& c : s) c = '0' + rng() % 4;
        for (auto& c : g) c = '0' + rng() % 4;
        if (Solution().getHint(s, g) != brute(s, g)) ok = false;
    }
    cout << (ok ? "OK 299" : "FAIL 299") << "\n";
}
