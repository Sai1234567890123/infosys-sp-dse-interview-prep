// LC 2606 Find the Substring With Maximum Cost
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumCostSubstring(string s, string chars, vector<int>& vals) {
        int val[26];
        for (int c = 0; c < 26; c++) val[c] = c + 1;             // default: position in the alphabet
        for (size_t i = 0; i < chars.size(); i++) val[chars[i] - 'a'] = vals[i];
        // Kadane: cur = best cost of a substring ending here (or the empty string, cost 0)
        int cur = 0, best = 0;
        for (char ch : s) {
            cur = max(0, cur + val[ch - 'a']);   // restart when the running sum goes negative
            best = max(best, cur);
        }
        return best;
    }
};
// ---- tests ----
int brute(string s, string chars, vector<int> vals) {
    int best = 0;
    for (size_t i = 0; i < s.size(); i++) { int c = 0;
        for (size_t j = i; j < s.size(); j++) {
            size_t p = chars.find(s[j]); c += p == string::npos ? s[j] - 'a' + 1 : vals[p]; best = max(best, c);
        } }
    return best;
}
int main() {
    bool ok = true;
    auto check = [&](string s, string ch, vector<int> v, int exp, const char* name) {
        int r = Solution().maximumCostSubstring(s, ch, v); if (r != exp) { ok = false; cout << name << " got " << r << "\n"; }
    };
    check("adaa", "d", {-1000}, 2, "ex1");
    check("abc", "abc", {-1,-1,-1}, 0, "ex2");
    mt19937 rng(2606);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 5);
        string alpha = "abcde"; shuffle(alpha.begin(), alpha.end(), rng);
        string ch = alpha.substr(0, 1 + rng() % 5); vector<int> v; for (size_t i = 0; i < ch.size(); i++) v.push_back((int)(rng() % 21) - 10);
        check(s, ch, v, brute(s, ch, v), "brute");
    }
    cout << (ok ? "OK 2606" : "FAIL 2606") << "\n";
}
