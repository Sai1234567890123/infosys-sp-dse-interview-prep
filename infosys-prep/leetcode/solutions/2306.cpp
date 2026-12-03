// LC 2306 Naming a Company
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long distinctNames(vector<string>& ideas) {
        unordered_set<string> group[26];                 // suffixes grouped by first letter
        for (auto& s : ideas) group[s[0] - 'a'].insert(s.substr(1));
        long long ans = 0;
        for (int a = 0; a < 26; a++)
            for (int b = a + 1; b < 26; b++) {
                long long common = 0;                    // suffixes present under both letters
                for (auto& suf : group[a]) if (group[b].count(suf)) common++;
                // a suffix from group a works with letter b only if b+suffix is new, and vice versa
                ans += 2 * (group[a].size() - common) * (group[b].size() - common);   // x2 for order
            }
        return ans;
    }
};
// ---- tests ----
long long brute(vector<string>& v) {
    set<string> s(v.begin(), v.end()); long long c = 0;
    for (auto& x : v) for (auto& y : v) {
        string a = x, b = y; swap(a[0], b[0]);
        if (!s.count(a) && !s.count(b)) c++;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<string> v = {"coffee","donuts","time","toffee"}; if (Solution().distinctNames(v) != 6) { ok = false; cout << "FAIL 2306 ex1\n"; } }
    { vector<string> v = {"lack","back"}; if (Solution().distinctNames(v) != 0) { ok = false; cout << "FAIL 2306 ex2\n"; } }
    mt19937 rng(4);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 12 + 2; set<string> s;
        while ((int)s.size() < n) { int len = rng() % 3 + 1; string w; for (int i = 0; i < len; i++) w += char('a' + rng() % 4); s.insert(w); }
        vector<string> v(s.begin(), s.end());
        if (Solution().distinctNames(v) != brute(v)) { ok = false; cout << "FAIL 2306 brute\n"; }
    }
    if (ok) cout << "OK 2306\n";
}
