// LC 2030 Smallest K-Length Subsequence With Occurrences of a Letter
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string smallestSubsequence(string s, int k, char letter, int repetition) {
        int n = s.size();
        int left = count(s.begin(), s.end(), letter);   // copies of letter at positions >= i
        int inSt = 0;                                    // copies of letter in the stack
        string st;
        for (int i = 0; i < n; i++) {
            char c = s[i];
            // pop a bigger char if we can still reach length k and still meet the letter quota
            while (!st.empty() && st.back() > c && (int)st.size() - 1 + (n - i) >= k) {
                if (st.back() == letter) {
                    if (inSt - 1 + left < repetition) break;   // cannot give up this copy
                    inSt--;
                }
                st.pop_back();
            }
            if ((int)st.size() < k) {
                if (c == letter) { st.push_back(c); inSt++; }
                else if (k - (int)st.size() > repetition - inSt) st.push_back(c);   // keep room for needed letters
            }
            if (c == letter) left--;
        }
        return st;
    }
};
// ---- tests ----
string brute(const string& s, int k, char L, int rep) {
    int n = s.size(); string best = "";
    for (int mask = 0; mask < (1 << n); mask++) {
        if (__builtin_popcount(mask) != k) continue;
        string t; for (int i = 0; i < n; i++) if (mask >> i & 1) t += s[i];
        if (count(t.begin(), t.end(), L) >= rep && (best.empty() || t < best)) best = t;
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().smallestSubsequence("leet", 3, 'e', 1) == "eet";
    ok &= Solution().smallestSubsequence("leetcode", 4, 'e', 2) == "ecde";
    ok &= Solution().smallestSubsequence("bb", 2, 'b', 2) == "bb";
    if (!ok) { cout << "FAIL 2030 examples\n"; return 0; }
    mt19937 rng(113);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 12; string s(n, 'a'); for (auto& c : s) c = 'a' + rng() % 4;
        char L = 'a' + rng() % 4; int occ = count(s.begin(), s.end(), L); if (occ == 0) continue;
        int rep = 1 + rng() % occ; int k = rep + rng() % (n - rep + 1);
        if (Solution().smallestSubsequence(s, k, L, rep) != brute(s, k, L, rep)) { ok = false; break; }
    }
    cout << (ok ? "OK 2030" : "FAIL 2030 brute") << "\n";
}
