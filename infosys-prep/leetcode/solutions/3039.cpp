// LC 3039 Apply Operations to Make String Empty
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string lastNonEmptyString(string s) {
        int cnt[26] = {0}, last[26];
        for (int i = 0; i < (int)s.size(); i++) { cnt[s[i] - 'a']++; last[s[i] - 'a'] = i; }
        int mx = *max_element(cnt, cnt + 26);
        // letters with the max count survive to the last round; their last copy is what remains
        vector<pair<int, char>> keep;
        for (int c = 0; c < 26; c++) if (cnt[c] == mx) keep.push_back({last[c], char('a' + c)});
        sort(keep.begin(), keep.end());                 // keep original order of those last copies
        string res;
        for (auto &p : keep) res += p.second;
        return res;
    }
};
// ---- tests ----
string brute(string s) {
    string prev = s;
    while (!s.empty()) {
        prev = s; bool rem[26] = {false}; string t;
        for (char c : s) { if (!rem[c - 'a']) rem[c - 'a'] = true; else t += c; }
        s = t;
    }
    return prev;
}
int main() {
    bool ok = true;
    ok &= Solution().lastNonEmptyString("aabcbbca") == "ba";
    ok &= Solution().lastNonEmptyString("abcd") == "abcd";
    mt19937 rng(3039);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) s += 'a' + rng() % 4;
        if (Solution().lastNonEmptyString(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 3039" : "FAIL 3039") << endl;
}
