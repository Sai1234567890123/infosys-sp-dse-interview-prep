// LC 3085 Minimum Deletions to Make String K-Special
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumDeletions(string word, int k) {
        vector<int> cnt(26, 0);
        for (char c : word) cnt[c - 'a']++;
        int best = INT_MAX;
        // try each existing frequency as the smallest kept frequency lo
        for (int lo : cnt) {
            if (lo == 0) continue;
            int del = 0;
            for (int c : cnt) {
                if (c < lo) del += c;                   // too rare: delete the letter entirely
                else if (c > lo + k) del += c - (lo + k);  // too common: trim down to lo + k
            }
            best = min(best, del);
        }
        return best;
    }
};
// ---- tests ----
int brute(string w, int k) {   // try every target frequency vector by brute force over a small alphabet
    vector<int> cnt(3, 0); for (char c : w) cnt[c - 'a']++; int best = INT_MAX;
    for (int a = 0; a <= cnt[0]; a++) for (int b = 0; b <= cnt[1]; b++) for (int c = 0; c <= cnt[2]; c++) {
        vector<int> v; if (a) v.push_back(a); if (b) v.push_back(b); if (c) v.push_back(c);
        if (!v.empty() && *max_element(v.begin(), v.end()) - *min_element(v.begin(), v.end()) > k) continue;
        best = min(best, cnt[0] - a + cnt[1] - b + cnt[2] - c);
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().minimumDeletions("aabcaba", 0) == 3;
    ok &= Solution().minimumDeletions("dabdcbdcdcd", 2) == 2;
    ok &= Solution().minimumDeletions("aaabaaa", 2) == 1;
    mt19937 rng(3085);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12, k = rng() % 4; string s; for (int i = 0; i < n; i++) s += 'a' + rng() % 3;
        if (Solution().minimumDeletions(s, k) != brute(s, k)) ok = false;
    }
    cout << (ok ? "OK 3085" : "FAIL 3085") << endl;
}
