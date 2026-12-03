// LC 763 Partition Labels
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> partitionLabels(string s) {
        int last[26];
        for (int i = 0; i < (int)s.size(); i++) last[s[i] - 'a'] = i;   // last position of each letter
        vector<int> res;
        int start = 0, end = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            end = max(end, last[s[i] - 'a']);    // this part must reach every letter's last copy
            if (i == end) {                      // nothing inside reaches further: cut here
                res.push_back(end - start + 1);
                start = i + 1;
            }
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(const string& s) {
    // cut after i is allowed iff no letter appears on both sides; cutting at every allowed place gives most parts
    vector<int> res; int prev = -1, n = s.size();
    for (int i = 0; i < n; i++) {
        bool can = true;
        for (int a = 0; a <= i && can; a++) for (int b = i + 1; b < n; b++) if (s[a] == s[b]) { can = false; break; }
        if (can) { res.push_back(i - prev); prev = i; }
    }
    return res;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, vector<int> exp) {
        vector<int> got = Solution().partitionLabels(s);
        if (got != exp) { ok = false; cout << "FAIL 763 " << s << "\n"; }
    };
    chk("ababcbacadefegdehijhklij", {9,7,8});
    chk("eccbbbbdec", {10});
    mt19937 rng(53);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 15; string s;
        for (int i = 0; i < n; i++) s += char('a' + rng() % 6);
        chk(s, brute(s));
    }
    cout << (ok ? "OK 763" : "FAIL 763") << "\n";
}
