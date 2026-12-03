// LC 2186 Minimum Number of Steps to Make Two Strings Anagram II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSteps(string s, string t) {
        int cnt[26] = {0};
        for (char c : s) cnt[c - 'a']++;
        for (char c : t) cnt[c - 'a']--;
        int steps = 0;
        for (int x : cnt) steps += abs(x);   // each surplus letter must be appended to the other string
        return steps;
    }
};
// ---- tests ----
int brute(string s, string t) {   // |s| + |t| - 2 * (size of multiset intersection), via sorted merge
    sort(s.begin(), s.end()); sort(t.begin(), t.end());
    size_t i = 0, j = 0; int common = 0;
    while (i < s.size() && j < t.size()) { if (s[i] == t[j]) { common++; i++; j++; } else if (s[i] < t[j]) i++; else j++; }
    return (int)(s.size() + t.size()) - 2 * common;
}
int main() {
    bool ok = true;
    { Solution s; if (s.minSteps("leetcode", "coats") != 7) { ok = false; cout << "FAIL 2186 ex1\n"; } }
    { Solution s; if (s.minSteps("night", "thing") != 0) { ok = false; cout << "FAIL 2186 ex2\n"; } }
    mt19937 rng(2186);
    for (int it = 0; it < 500 && ok; it++) {
        string a, b; int la = rng() % 10 + 1, lb = rng() % 10 + 1;
        for (int i = 0; i < la; i++) a += char('a' + rng() % 4);
        for (int i = 0; i < lb; i++) b += char('a' + rng() % 4);
        Solution s; if (s.minSteps(a, b) != brute(a, b)) { ok = false; cout << "FAIL 2186 brute\n"; }
    }
    if (ok) cout << "OK 2186\n";
}
