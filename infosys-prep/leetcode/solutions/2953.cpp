// LC 2953 Count Complete Substrings
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // count windows of seg where every letter occurs exactly 0 or k times (adjacency rule already holds)
    long long countIn(const string& seg, int k) {
        long long res = 0; int L = seg.size();
        for (int d = 1; d <= 26 && d * k <= L; d++) {  // d distinct letters -> window length exactly d*k
            int len = d * k, cnt[26] = {0}, exactK = 0;
            for (int r = 0; r < L; r++) {
                int c = seg[r] - 'a';
                if (cnt[c] == k) exactK--;
                if (++cnt[c] == k) exactK++;
                if (r >= len) {                         // slide: drop seg[r-len]
                    int o = seg[r - len] - 'a';
                    if (cnt[o] == k) exactK--;
                    if (--cnt[o] == k) exactK++;
                }
                // d letters with count k already use all d*k chars, so no other letters are present
                if (r >= len - 1 && exactK == d) res++;
            }
        }
        return res;
    }
public:
    int countCompleteSubstrings(string word, int k) {
        long long total = 0; int n = word.size();
        for (int i = 0; i < n; ) {                    // split where adjacent letters differ by more than 2
            int j = i + 1;
            while (j < n && abs(word[j] - word[j - 1]) <= 2) j++;
            total += countIn(word.substr(i, j - i), k);
            i = j;
        }
        return (int)total;
    }
};
// ---- tests ----
int brute(const string& w, int k) {
    int n = w.size(), c = 0;
    for (int i = 0; i < n; i++) {
        int cnt[26] = {0};
        for (int j = i; j < n; j++) {
            if (j > i && abs(w[j] - w[j - 1]) > 2) break;
            cnt[w[j] - 'a']++;
            bool good = true; for (int t = 0; t < 26; t++) if (cnt[t] && cnt[t] != k) good = false;
            if (good) c++;
        }
    }
    return c;
}
int main() {
    bool ok = true;
    auto chk = [&](string w, int k, int exp) { int r = Solution().countCompleteSubstrings(w, k); if (r != exp) { ok = false; cout << w << " " << k << " got " << r << " exp " << exp << "\n"; } };
    chk("igigee", 2, 3);
    chk("aaabbbccc", 3, 6);
    mt19937 rng(107);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 14; string w; for (int i = 0; i < n; i++) w += char('a' + rng() % 6);
        int k = 1 + rng() % 3; chk(w, k, brute(w, k));
    }
    cout << (ok ? "OK 2953" : "FAIL 2953") << "\n";
}
