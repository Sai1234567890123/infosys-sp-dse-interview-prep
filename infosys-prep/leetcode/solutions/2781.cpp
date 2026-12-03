// LC 2781 Length of the Longest Valid Substring
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestValidSubstring(string word, vector<string>& forbidden) {
        unordered_set<string> bad(forbidden.begin(), forbidden.end());
        int n = word.size(), left = 0, best = 0;
        for (int r = 0; r < n; r++) {
            // only substrings ending at r can be newly forbidden; they are at most 10 long
            for (int l = r; l >= max(left, r - 9); l--) {
                if (bad.count(word.substr(l, r - l + 1))) { left = l + 1; break; }  // window must start after l
            }
            best = max(best, r - left + 1);
        }
        return best;
    }
};
// ---- tests ----
int brute(const string& w, vector<string>& f) {
    int n = w.size(), best = 0;
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
        string s = w.substr(i, j - i + 1); bool good = true;
        for (auto &x : f) if (s.find(x) != string::npos) { good = false; break; }
        if (good) best = max(best, j - i + 1);
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](string w, vector<string> f, int exp) { int r = Solution().longestValidSubstring(w, f); if (r != exp) { ok = false; cout << w << " got " << r << " exp " << exp << "\n"; } };
    chk("cbaaaabc", {"aaa","cb"}, 4);
    chk("leetcode", {"de","le","e"}, 4);
    mt19937 rng(109);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 14; string w; for (int i = 0; i < n; i++) w += char('a' + rng() % 3);
        int m = 1 + rng() % 3; vector<string> f(m);
        for (auto &s : f) { int L = 1 + rng() % 3; for (int i = 0; i < L; i++) s += char('a' + rng() % 3); }
        chk(w, f, brute(w, f));
    }
    cout << (ok ? "OK 2781" : "FAIL 2781") << "\n";
}
