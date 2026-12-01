// LC 1849 Splitting a String Into Descending Consecutive Values
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // can s[pos..] be split into prev-1, prev-2, ... (at least one part)?
    bool dfs(const string& s, int pos, unsigned long long prev) {
        if (pos == (int)s.size()) return true;
        unsigned long long v = 0;
        for (int i = pos; i < (int)s.size(); i++) {
            v = v * 10 + (s[i] - '0');
            if (v >= prev) break;                 // only grows from here, can never equal prev-1
            if (v == prev - 1 && dfs(s, i + 1, v)) return true;
        }
        return false;
    }
public:
    bool splitString(string s) {
        unsigned long long first = 0;
        for (int i = 0; i + 1 < (int)s.size(); i++) {   // first part must leave at least one char
            first = first * 10 + (s[i] - '0');
            if (first > 10000000000ULL) break;            // too big: the rest (<= 9 digits) cannot be first-1
            if (dfs(s, i + 1, first)) return true;
        }
        return false;
    }
};
// ---- tests ----
bool brute(const string& s) {
    int n = s.size();
    for (int mask = 1; mask < (1 << (n - 1)); mask++) {   // bit i = cut after position i
        vector<long long> v; long long cur = 0;
        for (int i = 0; i < n; i++) {
            cur = cur * 10 + (s[i] - '0');
            if (i == n - 1 || (mask >> i & 1)) { v.push_back(cur); cur = 0; }
        }
        bool good = true;
        for (size_t i = 1; i < v.size(); i++) if (v[i - 1] - v[i] != 1) good = false;
        if (good) return true;
    }
    return false;
}
int main() {
    bool ok = true;
    if (Solution().splitString("1234") != false) { ok = false; cout << "FAIL 1849 ex1\n"; }
    if (Solution().splitString("050043") != true) { ok = false; cout << "FAIL 1849 ex2\n"; }
    if (Solution().splitString("9080701") != false) { ok = false; cout << "FAIL 1849 ex3\n"; }
    if (Solution().splitString("10009998") != true) { ok = false; cout << "FAIL 1849 own\n"; }
    if (Solution().splitString("99999999999999999999") != false) { ok = false; cout << "FAIL 1849 big\n"; }
    mt19937 rng(3);
    for (int t = 0; t < 3000 && ok; t++) {
        int n = rng() % 12 + 1; string s;
        // build some positive cases too
        if (rng() % 2) { long long x = rng() % 2000 + 1; s = ""; while ((int)s.size() < n && x >= 0) { string z(rng() % 2, '0'); s += z + to_string(x); x--; } }
        else for (int i = 0; i < n; i++) s += char('0' + rng() % 3 + (rng() % 2) * 7);
        if (s.size() > 16) s = s.substr(0, 16);
        if (brute(s) != Solution().splitString(s)) { ok = false; cout << "FAIL 1849 brute " << s << "\n"; }
    }
    if (ok) cout << "OK 1849\n";
}
