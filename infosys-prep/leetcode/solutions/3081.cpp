// LC 3081 Replace Question Marks in String to Minimize Its Value
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string minimizeStringValue(string s) {
        // value = sum over letters of C(count, 2): it only depends on the counts, not on positions
        int cnt[26] = {0};
        for (char c : s) if (c != '?') cnt[c - 'a']++;
        string chosen;
        for (char c : s) if (c == '?') {
            int best = 0;                                    // letter with the smallest count (ties -> smallest letter)
            for (int l = 1; l < 26; l++) if (cnt[l] < cnt[best]) best = l;
            cnt[best]++;
            chosen += char('a' + best);
        }
        sort(chosen.begin(), chosen.end());                  // same multiset, placed in order -> lexicographically smallest
        for (size_t i = 0, j = 0; i < s.size(); i++) if (s[i] == '?') s[i] = chosen[j++];
        return s;
    }
};
// ---- tests ----
long long value(const string& t) { int c[26] = {0}; long long v = 0; for (char ch : t) v += c[ch - 'a']++; return v; }
string brute(const string& s) {
    vector<int> q; for (size_t i = 0; i < s.size(); i++) if (s[i] == '?') q.push_back(i);
    string best; long long bv = LLONG_MAX; vector<int> pick(q.size(), 0);
    while (true) {
        string t = s; for (size_t i = 0; i < q.size(); i++) t[q[i]] = 'a' + pick[i];
        long long v = value(t);
        if (v < bv || (v == bv && t < best)) { bv = v; best = t; }
        size_t i = 0; while (i < q.size() && pick[i] == 25) pick[i++] = 0;
        if (i == q.size()) break;
        pick[i]++;
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().minimizeStringValue("???") == "abc";
    ok &= Solution().minimizeStringValue("a?a?") == "abac";
    if (!ok) cout << "FAIL 3081 example\n";
    mt19937 rng(61);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 40, q = 1 + rng() % 3; string s(n, 'a');
        for (auto &c : s) c = 'a' + rng() % 26;
        for (int i = 0; i < q; i++) s[rng() % n] = '?';
        if (Solution().minimizeStringValue(s) != brute(s)) { ok = false; cout << "FAIL 3081 brute " << s << "\n"; }
    }
    if (ok) cout << "OK 3081\n";
}
