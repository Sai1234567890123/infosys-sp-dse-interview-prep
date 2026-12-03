// LC 767 Reorganize String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string reorganizeString(string s) {
        int n = s.size();
        vector<int> cnt(26, 0);
        for (char c : s) cnt[c - 'a']++;
        int top = max_element(cnt.begin(), cnt.end()) - cnt.begin();
        if (cnt[top] > (n + 1) / 2) return "";          // too many copies to separate
        string res(n, ' ');
        int pos = 0;
        auto place = [&](int c) {                        // fill 0,2,4,... then 1,3,5,...
            while (cnt[c]-- > 0) {
                res[pos] = char('a' + c);
                pos += 2;
                if (pos >= n) pos = 1;
            }
        };
        place(top);                                      // most frequent letter goes first
        for (int c = 0; c < 26; c++) if (c != top) place(c);
        return res;
    }
};
// ---- tests ----
bool valid(string in, string out) {
    for (size_t i = 1; i < out.size(); i++) if (out[i] == out[i-1]) return false;
    sort(in.begin(), in.end()); sort(out.begin(), out.end()); return in == out;
}
bool possible(string s) {   // brute: try every permutation
    sort(s.begin(), s.end());
    do { bool f = true; for (size_t i = 1; i < s.size(); i++) if (s[i] == s[i-1]) f = false; if (f) return true; } while (next_permutation(s.begin(), s.end()));
    return false;
}
int main() {
    bool ok = true;
    { Solution s; if (!valid("aab", s.reorganizeString("aab"))) { ok = false; cout << "FAIL 767 ex1\n"; } }
    { Solution s; if (s.reorganizeString("aaab") != "") { ok = false; cout << "FAIL 767 ex2\n"; } }
    mt19937 rng(767);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 8 + 1; string a; for (int i = 0; i < n; i++) a += char('a' + rng() % 3);
        Solution s; string r = s.reorganizeString(a);
        bool good = possible(a) ? valid(a, r) : r == "";
        if (!good) { ok = false; cout << "FAIL 767 brute\n"; }
    }
    if (ok) cout << "OK 767\n";
}
