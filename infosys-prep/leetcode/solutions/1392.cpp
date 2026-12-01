// LC 1392 Longest Happy Prefix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string longestPrefix(string s) {
        int n = s.size();
        vector<int> pi(n, 0);                        // KMP prefix function
        for (int i = 1; i < n; i++) {
            int j = pi[i - 1];
            while (j > 0 && s[i] != s[j]) j = pi[j - 1];  // fall back to shorter border
            if (s[i] == s[j]) j++;
            pi[i] = j;
        }
        return s.substr(0, pi[n - 1]);               // longest proper border of whole string
    }
};
// ---- tests ----
string brute(string s) {
    for (int L = s.size() - 1; L > 0; L--) if (s.substr(0, L) == s.substr(s.size() - L)) return s.substr(0, L);
    return "";
}
int main() {
    bool ok = true; Solution s;
    ok &= s.longestPrefix("level") == "l"; ok &= s.longestPrefix("ababab") == "abab";
    mt19937 rng(8);
    for (int it = 0; it < 500; it++) {
        int n = rng() % 12 + 1; string t; for (int i = 0; i < n; i++) t += char('a' + rng() % 2);
        if (s.longestPrefix(t) != brute(t)) ok = false;
    }
    cout << (ok ? "OK 1392" : "FAIL 1392") << endl;
}
