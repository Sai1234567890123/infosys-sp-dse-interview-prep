// LC 3035 Maximum Palindromes After Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxPalindromesAfterOperations(vector<string>& words) {
        // swaps let us redistribute all letters freely; only word lengths are fixed
        int cnt[26] = {};
        vector<int> lens;
        for (auto &w : words) {
            for (char c : w) cnt[c - 'a']++;
            lens.push_back(w.size());
        }
        int pairs = 0;                          // matching letter pairs available
        for (int c = 0; c < 26; c++) pairs += cnt[c] / 2;
        sort(lens.begin(), lens.end());         // cheapest words first
        int made = 0;
        for (int L : lens) {
            if (pairs < L / 2) break;           // a word of length L needs L/2 pairs (middle letter is free)
            pairs -= L / 2;
            made++;
        }
        return made;
    }
};
// ---- tests ----
int brute(vector<string> w) {                   // try every arrangement of all letters
    string all; vector<int> lens;
    for (auto &s : w) { all += s; lens.push_back(s.size()); }
    sort(all.begin(), all.end());
    int best = 0;
    do {
        int pos = 0, c = 0;
        for (int L : lens) {
            string t = all.substr(pos, L); pos += L;
            string r = t; reverse(r.begin(), r.end());
            if (r == t) c++;
        }
        best = max(best, c);
    } while (next_permutation(all.begin(), all.end()));
    return best;
}
int main() {
    bool ok = true;
    { vector<string> w{"abbb","ba","aa"}; ok &= Solution().maxPalindromesAfterOperations(w) == 3; }
    { vector<string> w{"abc","ab"}; ok &= Solution().maxPalindromesAfterOperations(w) == 2; }
    { vector<string> w{"cd","ef","a"}; ok &= Solution().maxPalindromesAfterOperations(w) == 1; }
    mt19937 rng(19);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 4, total = 0; vector<string> w;
        for (int i = 0; i < n && total < 8; i++) {
            int L = 1 + rng() % 3; if (total + L > 8) L = 8 - total;
            string s(L, 'a'); for (auto &c : s) c = 'a' + rng() % 3;
            w.push_back(s); total += L;
        }
        if (Solution().maxPalindromesAfterOperations(w) != brute(w)) { ok = false; cout << "FAIL 3035 case\n"; }
    }
    cout << (ok ? "OK 3035" : "FAIL 3035") << "\n";
}
