// LC 2531 Make Number of Distinct Characters Equal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isItPossible(string word1, string word2) {
        int c1[26] = {0}, c2[26] = {0};
        for (char ch : word1) c1[ch - 'a']++;
        for (char ch : word2) c2[ch - 'a']++;
        auto distinct = [](int* c) { int d = 0; for (int i = 0; i < 26; i++) d += c[i] > 0; return d; };
        // only the letters matter, not the positions: try every pair (a from word1, b from word2)
        for (int a = 0; a < 26; a++) if (c1[a])
            for (int b = 0; b < 26; b++) if (c2[b]) {
                c1[a]--; c2[a]++; c2[b]--; c1[b]++;      // do the swap on the counts
                bool eq = distinct(c1) == distinct(c2);
                c1[a]++; c2[a]--; c2[b]++; c1[b]--;      // undo it
                if (eq) return true;
            }
        return false;
    }
};
// ---- tests ----
bool brute(const string& a, const string& b) {
    for (size_t i = 0; i < a.size(); i++) for (size_t j = 0; j < b.size(); j++) {
        string x = a, y = b; swap(x[i], y[j]);
        if (set<char>(x.begin(), x.end()).size() == set<char>(y.begin(), y.end()).size()) return true;
    }
    return false;
}
int main() {
    bool ok = true;
    ok &= Solution().isItPossible("ac", "b") == false;
    ok &= Solution().isItPossible("abcc", "aab") == true;
    ok &= Solution().isItPossible("abcde", "fghij") == true;
    if (!ok) cout << "FAIL 2531 example\n";
    mt19937 rng(37);
    for (int it = 0; it < 600 && ok; it++) {
        int n1 = 1 + rng() % 7, n2 = 1 + rng() % 7, al = 1 + rng() % 6; string a(n1, 'a'), b(n2, 'a');
        for (auto &c : a) c = 'a' + rng() % al;
        for (auto &c : b) c = 'a' + rng() % al;
        if (Solution().isItPossible(a, b) != brute(a, b)) { ok = false; cout << "FAIL 2531 brute\n"; }
    }
    if (ok) cout << "OK 2531\n";
}
