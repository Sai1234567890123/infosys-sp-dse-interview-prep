// LC 2663 Lexicographically Smallest Beautiful String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string smallestBeautifulString(string s, int k) {
        int n = s.size();
        // no palindrome of length >= 2  <=>  s[i] != s[i-1] and s[i] != s[i-2] for every i
        auto okAt = [&](int i, char c) { return (i < 1 || s[i - 1] != c) && (i < 2 || s[i - 2] != c); };
        for (int i = n - 1; i >= 0; i--) {             // rightmost position we can increase
            for (char c = s[i] + 1; c < 'a' + k; c++) {
                if (!okAt(i, c)) continue;
                s[i] = c;
                for (int j = i + 1; j < n; j++)         // fill the rest as small as possible
                    for (char d = 'a'; ; d++) if (okAt(j, d)) { s[j] = d; break; }   // k >= 4 so 'a'..'c' always suffice
                return s;
            }
        }
        return "";
    }
};
// ---- tests ----
bool beautiful(const string& t, int k) { for (int i = 0; i < (int)t.size(); i++) { if (t[i] >= 'a' + k) return false; if (i >= 1 && t[i] == t[i - 1]) return false; if (i >= 2 && t[i] == t[i - 2]) return false; } return true; }
string brute(string s, int k) {
    int n = s.size();
    while (true) {   // increment as a base-k number
        int i = n - 1; while (i >= 0 && s[i] == 'a' + k - 1) { s[i] = 'a'; i--; }
        if (i < 0) return "";
        s[i]++;
        if (beautiful(s, k)) return s;
    }
}
int main() {
    bool ok = true;
    ok &= Solution().smallestBeautifulString("abcz", 26) == "abda";
    ok &= Solution().smallestBeautifulString("dc", 4) == "";
    if (!ok) { cout << "FAIL 2663 examples\n"; return 0; }
    mt19937 rng(109);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 6, k = 4 + rng() % 2; string s;
        while (true) { s.assign(n, 'a'); for (auto& c : s) c = 'a' + rng() % k; if (beautiful(s, k)) break; }
        if (Solution().smallestBeautifulString(s, k) != brute(s, k)) { ok = false; break; }
    }
    cout << (ok ? "OK 2663" : "FAIL 2663 brute") << "\n";
}
