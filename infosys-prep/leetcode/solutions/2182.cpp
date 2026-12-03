// LC 2182 Construct String With Repeat Limit
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string repeatLimitedString(string s, int repeatLimit) {
        int cnt[26] = {0};
        for (char c : s) cnt[c - 'a']++;
        string res;
        int i = 25;                               // current largest letter with copies left
        while (true) {
            while (i >= 0 && cnt[i] == 0) i--;
            if (i < 0) break;
            int take = min(cnt[i], repeatLimit);  // as many of the largest letter as allowed
            res.append(take, char('a' + i));
            cnt[i] -= take;
            if (cnt[i] == 0) continue;            // used up: move on to smaller letters
            int j = i - 1;                        // still left: insert ONE next-largest letter as a breaker
            while (j >= 0 && cnt[j] == 0) j--;
            if (j < 0) break;                     // nothing can separate them: stop here
            res += char('a' + j);
            cnt[j]--;
        }
        return res;
    }
};
// ---- tests ----
string best;
void gen(int cnt[], string& cur, int lim) {       // brute: every valid string from the multiset
    if (cur > best) best = cur;
    for (int c = 0; c < 3; c++) if (cnt[c]) {
        int run = 0; for (int k = (int)cur.size() - 1; k >= 0 && cur[k] == 'a' + c; k--) run++;
        if (run >= lim) continue;
        cnt[c]--; cur += char('a' + c); gen(cnt, cur, lim); cur.pop_back(); cnt[c]++;
    }
}
int main() {
    bool ok = true;
    ok &= Solution().repeatLimitedString("cczazcc", 3) == "zzcccac";
    ok &= Solution().repeatLimitedString("aababab", 2) == "bbabaa";
    mt19937 rng(131);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 7; string s(n, 'a'); for (auto& c : s) c = char('a' + rng() % 3);
        int lim = 1 + rng() % n; int cnt[3] = {0, 0, 0}; for (char c : s) cnt[c - 'a']++;
        best = ""; string cur; gen(cnt, cur, lim);
        if (Solution().repeatLimitedString(s, lim) != best) ok = false;
    }
    cout << (ok ? "OK 2182" : "FAIL 2182") << "\n";
}
