// LC 1910 Remove All Occurrences of a Substring
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string removeOccurrences(string s, string part) {
        string res;  // works like a stack of characters
        size_t m = part.size();
        for (char c : s) {
            res.push_back(c);
            // the leftmost occurrence always ends at the newest character, so check the tail only
            if (res.size() >= m && res.compare(res.size() - m, m, part) == 0) res.resize(res.size() - m);
        }
        return res;
    }
};
// ---- tests ----
string brute(string s, const string& p) {
    size_t pos;
    while ((pos = s.find(p)) != string::npos) s.erase(pos, p.size());
    return s;
}
int main() {
    bool ok = true;
    if (Solution().removeOccurrences("daabcbaabcbc", "abc") != "dab") { ok = false; cout << "FAIL 1910 ex1\n"; }
    if (Solution().removeOccurrences("axxxxyyyyb", "xy") != "ab") { ok = false; cout << "FAIL 1910 ex2\n"; }
    mt19937 rng(11);
    for (int t = 0; t < 1000 && ok; t++) {
        int n = rng() % 15 + 1, m = rng() % 3 + 1; string s, p;
        for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        for (int i = 0; i < m; i++) p += char('a' + rng() % 2);
        if (brute(s, p) != Solution().removeOccurrences(s, p)) { ok = false; cout << "FAIL 1910 brute " << s << " " << p << "\n"; }
    }
    if (ok) cout << "OK 1910\n";
}
