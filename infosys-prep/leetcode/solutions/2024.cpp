// LC 2024 Maximize the Confusion of an Exam
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // longest window containing at most k characters different from c
    int longest(const string& s, int k, char c) {
        int l = 0, bad = 0, best = 0;
        for (int r = 0; r < (int)s.size(); r++) {
            bad += s[r] != c;
            while (bad > k) bad -= s[l++] != c;   // too many flips needed: shrink from the left
            best = max(best, r - l + 1);
        }
        return best;
    }
public:
    int maxConsecutiveAnswers(string answerKey, int k) {
        return max(longest(answerKey, k, 'T'), longest(answerKey, k, 'F'));
    }
};
// ---- tests ----
int brute(const string& s, int k) {
    int n = s.size(), best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (__builtin_popcount(mask) > k) continue;
        string t = s; for (int i = 0; i < n; i++) if (mask >> i & 1) t[i] = t[i] == 'T' ? 'F' : 'T';
        int run = 0; for (int i = 0; i < n; i++) { run = (i && t[i] == t[i-1]) ? run + 1 : 1; best = max(best, run); }
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().maxConsecutiveAnswers("TTFF", 2) == 4;
    ok &= Solution().maxConsecutiveAnswers("TFFT", 1) == 3;
    ok &= Solution().maxConsecutiveAnswers("TTFTTFTT", 1) == 5;
    if (!ok) cout << "FAIL 2024 example\n";
    mt19937 rng(41);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10, k = 1 + rng() % n; string s(n, 'T'); for (auto &c : s) c = rng() % 2 ? 'T' : 'F';
        if (Solution().maxConsecutiveAnswers(s, k) != brute(s, k)) { ok = false; cout << "FAIL 2024 brute\n"; }
    }
    if (ok) cout << "OK 2024\n";
}
