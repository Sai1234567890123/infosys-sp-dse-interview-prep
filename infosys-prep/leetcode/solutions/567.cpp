// LC 567 Permutation in String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool checkInclusion(string s1, string s2) {
        int m = s1.size(), n = s2.size();
        if (m > n) return false;
        int cnt[26] = {0}, bad = 0;      // cnt = need - window; bad = letters whose cnt != 0
        for (char c : s1) cnt[c - 'a']++;
        for (int c = 0; c < 26; c++) if (cnt[c]) bad++;
        auto upd = [&](int c, int d) {
            if (cnt[c] == 0) bad++;
            cnt[c] += d;
            if (cnt[c] == 0) bad--;
        };
        for (int i = 0; i < n; i++) {
            upd(s2[i] - 'a', -1);                    // char enters window
            if (i >= m) upd(s2[i - m] - 'a', +1);    // char leaves window
            if (i >= m - 1 && bad == 0) return true; // window counts equal s1 counts
        }
        return false;
    }
};
// ---- tests ----
bool brute(string a, string b) { sort(a.begin(), a.end()); for (size_t i = 0; i + a.size() <= b.size(); i++) { string t = b.substr(i, a.size()); sort(t.begin(), t.end()); if (t == a) return true; } return false; }
int main() {
    bool ok = true;
    auto chk = [&](string a, string b, bool exp) { bool r = Solution().checkInclusion(a, b); if (r != exp) { ok = false; printf("FAIL 567 %s %s\n", a.c_str(), b.c_str()); } };
    chk("ab", "eidbaooo", true); chk("ab", "eidboaoo", false);
    mt19937 rng(6);
    for (int t = 0; t < 400; t++) { string a, b; int n = rng() % 10 + 1, m = rng() % 4 + 1; for (int i = 0; i < n; i++) b += 'a' + rng() % 3; for (int i = 0; i < m; i++) a += 'a' + rng() % 3; chk(a, b, brute(a, b)); }
    if (ok) puts("OK 567");
}
