// LC 2060 Check if an Original String Exists Given Two Encoded Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
    string a, b;
    int n1, n2;
    vector<char> dead;                       // memo of states already shown to fail
    static const int OFF = 1000;             // diff lies in [-999, 999]
    // diff = (letters s2 has produced) - (letters s1 has produced); unmatched part is all wildcards
    bool go(int i, int j, int diff) {
        if (i == n1 && j == n2) return diff == 0;
        char& memo = dead[((size_t)i * (n2 + 1) + j) * 2001 + diff + OFF];
        if (memo) return false;
        bool res = false;
        if (i < n1 && isdigit(a[i])) {
            // s1 has a number here: try every way to read 1..3 digits as one count
            for (int k = i, val = 0; k < n1 && isdigit(a[k]) && !res; k++) {
                val = val * 10 + (a[k] - '0');
                res = go(k + 1, j, diff - val);
            }
        } else if (j < n2 && isdigit(b[j])) {
            for (int k = j, val = 0; k < n2 && isdigit(b[k]) && !res; k++) {
                val = val * 10 + (b[k] - '0');
                res = go(i, k + 1, diff + val);
            }
        } else if (diff == 0) {
            // both sides at a letter and level: letters must match
            if (i < n1 && j < n2 && a[i] == b[j]) res = go(i + 1, j + 1, 0);
        } else if (diff > 0) {
            if (i < n1) res = go(i + 1, j, diff - 1);  // s1's letter fills one of s2's wildcards
        } else {
            if (j < n2) res = go(i, j + 1, diff + 1);  // s2's letter fills one of s1's wildcards
        }
        if (!res) memo = 1;
        return res;
    }
public:
    bool possiblyEquals(string s1, string s2) {
        a = s1; b = s2; n1 = a.size(); n2 = b.size();
        dead.assign((size_t)(n1 + 1) * (n2 + 1) * 2001, 0);
        return go(0, 0, 0);
    }
};
// ---- tests ----
// brute: list every expansion (letters and '?') of each encoded string and look for a compatible pair
void expand(const string& s, size_t i, string cur, set<string>& out) {
    if (i == s.size()) { out.insert(cur); return; }
    if (!isdigit(s[i])) { expand(s, i + 1, cur + s[i], out); return; }
    for (size_t k = i, val = 0; k < s.size() && isdigit(s[k]); k++) {
        val = val * 10 + (s[k] - '0');
        // all digits of a run must be consumed as numbers; next piece continues at k+1
        expand(s, k + 1, cur + string(val, '?'), out);
    }
}
bool brute(const string& s1, const string& s2) {
    set<string> A, B; expand(s1, 0, "", A); expand(s2, 0, "", B);
    for (auto& x : A) for (auto& y : B) {
        if (x.size() != y.size()) continue;
        bool okk = true; for (size_t i = 0; i < x.size() && okk; i++) if (x[i] != '?' && y[i] != '?' && x[i] != y[i]) okk = false;
        if (okk) return true;
    }
    return false;
}
int main() {
    bool ok = true;
    ok &= Solution().possiblyEquals("internationalization", "i18n") == true;
    ok &= Solution().possiblyEquals("l123e", "44") == true;
    ok &= Solution().possiblyEquals("a5b", "c5b") == false;
    mt19937 rng(97);
    auto gen = [&]() {   // letters a/b and digit runs of length <= 2 using digits 1..3
        string s; int len = 1 + rng() % 6;
        while ((int)s.size() < len) {
            if (rng() % 2) s += "ab"[rng() % 2];
            else { if (!s.empty() && isdigit(s.back())) { s += "ab"[rng() % 2]; continue; } int r = 1 + rng() % 2; for (int t = 0; t < r; t++) s += '1' + rng() % 3; }
        }
        return s;
    };
    int trues = 0;
    for (int it = 0; it < 600 && ok; it++) {
        string s1 = gen(), s2 = gen();
        bool want = brute(s1, s2); trues += want;
        if (Solution().possiblyEquals(s1, s2) != want) { ok = false; cout << "mismatch " << s1 << " " << s2 << "\n"; }
    }
    for (int it = 0; it < 300 && ok; it++) {   // encode one random original string two ways -> must be true
        string orig; int L = 1 + rng() % 8; for (int i = 0; i < L; i++) orig += "ab"[rng() % 2];
        auto enc = [&]() {
            string s; int i = 0, digitRun = 0;
            while (i < L) {
                int len = 1 + rng() % min(3, L - i);
                if (rng() % 2 && digitRun < 3) { s += char('0' + len); digitRun++; }
                else { s += orig.substr(i, len); digitRun = 0; }
                i += len;
            }
            return s;
        };
        string s1 = enc(), s2 = enc();
        if (!Solution().possiblyEquals(s1, s2) || !brute(s1, s2)) { ok = false; cout << "mismatch enc " << s1 << " " << s2 << "\n"; }
    }
    string big1, big2; for (int i = 0; i < 10; i++) { big1 += "999a"; big2 += "a999"; }
    ok &= Solution().possiblyEquals(big1, big2) == true;
    cout << (ok ? "OK 2060" : "FAIL 2060") << " (random true cases: " << trues << ")\n";
}
