// LC 1930 Unique Length-3 Palindromic Subsequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countPalindromicSubsequence(string s) {
        int n = s.size();
        vector<int> first(26, -1), last(26, -1);
        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            if (first[c] == -1) first[c] = i;
            last[c] = i;
        }
        int ans = 0;
        for (int c = 0; c < 26; c++) {
            if (first[c] == -1 || last[c] - first[c] < 2) continue;
            // palindromes c?c: count distinct middle letters strictly between first and last c
            bool mid[26] = {false};
            for (int i = first[c] + 1; i < last[c]; i++) mid[s[i] - 'a'] = true;
            for (int m = 0; m < 26; m++) ans += mid[m];
        }
        return ans;
    }
};
// ---- tests ----
int brute(const string& s) {
    set<string> st; int n = s.size();
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++)
        if (s[i] == s[k]) st.insert(string{s[i], s[j], s[k]});
    return st.size();
}
int main() {
    bool ok = true;
    ok &= Solution().countPalindromicSubsequence("aabca") == 3;
    ok &= Solution().countPalindromicSubsequence("adc") == 0;
    ok &= Solution().countPalindromicSubsequence("bbcbaba") == 4;
    if (!ok) { cout << "FAIL 1930 examples\n"; return 0; }
    mt19937 rng(5);
    for (int it = 0; it < 400; it++) {
        int n = 3 + rng() % 12; string s(n, 'a'); for (auto &c : s) c = 'a' + rng() % 4;
        if (Solution().countPalindromicSubsequence(s) != brute(s)) { ok = false; break; }
    }
    cout << (ok ? "OK 1930" : "FAIL 1930 brute") << "\n";
}
