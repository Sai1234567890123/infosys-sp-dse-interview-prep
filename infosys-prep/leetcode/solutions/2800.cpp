// LC 2800 Shortest String That Contains Three Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // shortest string that has s as prefix-part and contains t, using the largest overlap
    string merge(const string& s, const string& t) {
        if (s.find(t) != string::npos) return s;        // t already inside s
        if (t.find(s) != string::npos) return t;        // s already inside t
        for (int k = min(s.size(), t.size()); k > 0; k--)
            if (s.compare(s.size() - k, k, t, 0, k) == 0)   // suffix of s == prefix of t
                return s + t.substr(k);
        return s + t;
    }
public:
    string minimumString(string a, string b, string c) {
        vector<string> v{a, b, c};
        sort(v.begin(), v.end());
        string best;
        do {                                            // try all 6 orders
            string cand = merge(merge(v[0], v[1]), v[2]);
            if (best.empty() || cand.size() < best.size() ||
                (cand.size() == best.size() && cand < best))
                best = cand;
        } while (next_permutation(v.begin(), v.end()));
        return best;
    }
};
// ---- tests ----
string brute(const string& a, const string& b, const string& c) {   // smallest string by (length, lex)
    for (size_t L = max({a.size(), b.size(), c.size()}); ; L++)
        for (int m = 0; m < (1 << L); m++) {
            string s(L, 'a');
            for (size_t i = 0; i < L; i++) if (m >> (L - 1 - i) & 1) s[i] = 'b';
            if (s.find(a) != string::npos && s.find(b) != string::npos && s.find(c) != string::npos) return s;
        }
}
int main() {
    bool ok = true;
    ok &= Solution().minimumString("abc", "bca", "aaa") == "aaabca";
    ok &= Solution().minimumString("ab", "ba", "aba") == "aba";
    mt19937 rng(53);
    auto rs = [&]() { string s(1 + rng() % 4, 'a'); for (auto& ch : s) ch = 'a' + rng() % 2; return s; };
    for (int it = 0; it < 500 && ok; it++) {
        string a = rs(), b = rs(), c = rs();
        if (Solution().minimumString(a, b, c) != brute(a, b, c)) { ok = false; cout << "FAIL 2800 " << a << " " << b << " " << c << "\n"; }
    }
    cout << (ok ? "OK 2800" : "FAIL 2800") << "\n";
}
