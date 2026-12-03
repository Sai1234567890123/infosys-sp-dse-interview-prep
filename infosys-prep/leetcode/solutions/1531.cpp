// LC 1531 String Compression II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int n;
    string s;
    vector<vector<int>> memo;
    static int encLen(int cnt) {                 // length of "c" + count in run-length encoding
        return cnt == 1 ? 1 : cnt < 10 ? 2 : cnt < 100 ? 3 : 4;
    }
    // best(i, k) = shortest encoding of s[i..] with at most k deletions left
    int best(int i, int k) {
        if (n - i <= k) return 0;                // can delete everything that is left
        int& r = memo[i][k];
        if (r != -1) return r;
        r = k > 0 ? best(i + 1, k - 1) : INT_MAX;   // option 1: delete s[i]
        // option 2: keep s[i] as the start of a run; delete the other chars inside s[i..j]
        int same = 0, diff = 0;
        for (int j = i; j < n; j++) {
            if (s[j] == s[i]) same++; else diff++;
            if (diff > k) break;
            r = min(r, encLen(same) + best(j + 1, k - diff));
        }
        return r;
    }
public:
    int getLengthOfOptimalCompression(string s, int k) {
        this->s = s; n = s.size();
        memo.assign(n + 1, vector<int>(k + 1, -1));
        return best(0, k);
    }
};
// ---- tests ----
int encode(const string& t) {
    int len = 0;
    for (size_t i = 0; i < t.size(); ) { size_t j = i; while (j < t.size() && t[j] == t[i]) j++; int c = j - i; len += 1 + (c > 1 ? to_string(c).size() : 0); i = j; }
    return len;
}
int brute(const string& s, int k) {
    int n = s.size(), best = INT_MAX;
    for (int m = 0; m < (1 << n); m++) { if (__builtin_popcount(m) > k) continue; string t; for (int i = 0; i < n; i++) if (!(m >> i & 1)) t += s[i]; best = min(best, encode(t)); }
    return best;
}
int main() {
    bool ok = true;
    if (Solution().getLengthOfOptimalCompression("aaabcccd", 2) != 4) { ok = false; cout << "FAIL 1531 ex1\n"; }
    if (Solution().getLengthOfOptimalCompression("aabbaa", 2) != 2) { ok = false; cout << "FAIL 1531 ex2\n"; }
    if (Solution().getLengthOfOptimalCompression("aaaaaaaaaaa", 0) != 3) { ok = false; cout << "FAIL 1531 ex3\n"; }
    mt19937 rng(34);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 13 + 1, k = rng() % (n + 1); string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        if (rng() % 3 == 0) s = string(10 + rng() % 3, 'a') + s.substr(0, 2);
        k = min(k, (int)s.size());
        if (Solution().getLengthOfOptimalCompression(s, k) != brute(s, k)) { ok = false; cout << "FAIL 1531 brute " << s << " " << k << "\n"; }
    }
    if (ok) cout << "OK 1531\n";
}
