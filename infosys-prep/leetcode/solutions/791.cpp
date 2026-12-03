// LC 791 Custom Sort String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string customSortString(string order, string s) {
        int cnt[26] = {0};
        for (char c : s) cnt[c - 'a']++;
        string res;
        for (char c : order) { res += string(cnt[c - 'a'], c); cnt[c - 'a'] = 0; }  // ordered letters first
        for (int c = 0; c < 26; c++) res += string(cnt[c], 'a' + c);                 // leftovers anywhere
        return res;
    }
};
// ---- tests ----
// any valid permutation is accepted: check it is a permutation and respects order
bool valid(const string &order, const string &s, const string &r) {
    string a = s, b = r; sort(a.begin(), a.end()); sort(b.begin(), b.end()); if (a != b) return false;
    vector<int> pos(26, -1); for (int i = 0; i < (int)order.size(); i++) pos[order[i] - 'a'] = i;
    int last = -1; for (char c : r) if (pos[c - 'a'] >= 0) { if (pos[c - 'a'] < last) return false; last = pos[c - 'a']; }
    return true;
}
int main() {
    bool ok = true;
    ok &= valid("cba", "abcd", Solution().customSortString("cba", "abcd"));
    ok &= valid("bcafg", "abcd", Solution().customSortString("bcafg", "abcd"));
    mt19937 rng(791);
    for (int it = 0; it < 300 && ok; it++) {
        string al = "abcdefgh"; shuffle(al.begin(), al.end(), rng); string order = al.substr(0, 1 + rng() % 8);
        string s; int n = 1 + rng() % 12; for (int i = 0; i < n; i++) s += 'a' + rng() % 8;
        ok &= valid(order, s, Solution().customSortString(order, s));
    }
    cout << (ok ? "OK 791" : "FAIL 791") << endl;
}
