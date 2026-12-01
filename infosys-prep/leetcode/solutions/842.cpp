// LC 842 Split Array into Fibonacci Sequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
    bool dfs(const string& s, int pos, vector<int>& seq) {
        if (pos == (int)s.size()) return seq.size() >= 3;
        long long v = 0;
        for (int i = pos; i < (int)s.size(); i++) {
            if (i > pos && s[pos] == '0') break;       // no leading zeros (except "0" itself)
            v = v * 10 + (s[i] - '0');
            if (v > INT_MAX) break;                    // every number must fit in a 32-bit int
            int k = seq.size();
            if (k >= 2) {
                long long need = (long long)seq[k - 1] + seq[k - 2];
                if (v < need) continue;
                if (v > need) break;                   // only grows from here
            }
            seq.push_back((int)v);
            if (dfs(s, i + 1, seq)) return true;
            seq.pop_back();
        }
        return false;
    }
public:
    vector<int> splitIntoFibonacci(string num) {
        vector<int> seq;
        if (dfs(num, 0, seq)) return seq;
        return {};
    }
};
// ---- tests ----
bool valid(const string& s, vector<int>& f) {
    if (f.size() < 3) return false;
    string j; for (int x : f) j += to_string(x);
    if (j != s) return false;
    for (size_t i = 2; i < f.size(); i++) if ((long long)f[i - 2] + f[i - 1] != f[i]) return false;
    return true;
}
bool bruteExists(const string& s) {
    int n = s.size();
    for (int mask = 0; mask < (1 << (n - 1)); mask++) {
        vector<string> p; string cur;
        for (int i = 0; i < n; i++) { cur += s[i]; if (i == n - 1 || (mask >> i & 1)) { p.push_back(cur); cur = ""; } }
        if (p.size() < 3) continue;
        bool g = true; vector<long long> v;
        for (auto& x : p) { if (x.size() > 1 && x[0] == '0') g = false; v.push_back(stoll(x)); }
        for (size_t i = 2; i < v.size() && g; i++) if (v[i - 2] + v[i - 1] != v[i]) g = false;
        if (g) return true;
    }
    return false;
}
int main() {
    bool ok = true;
    { string s = "1101111"; auto r = Solution().splitIntoFibonacci(s); if (!valid(s, r)) { ok = false; cout << "FAIL 842 ex1\n"; } }
    if (!Solution().splitIntoFibonacci("112358130").empty()) { ok = false; cout << "FAIL 842 ex2\n"; }
    if (!Solution().splitIntoFibonacci("0123").empty()) { ok = false; cout << "FAIL 842 ex3\n"; }
    mt19937 rng(25);
    for (int t = 0; t < 1000 && ok; t++) {
        string s;
        if (rng() % 2) { long long a = rng() % 20, b = rng() % 20; s = to_string(a) + to_string(b); while (s.size() < 10) { long long c = a + b; s += to_string(c); a = b; b = c; } if (rng() % 2) s[rng() % s.size()] = '0' + rng() % 10; }
        else { int n = rng() % 10 + 1; for (int i = 0; i < n; i++) s += char('0' + rng() % 3); }
        if (s.size() > 14) s = s.substr(0, 14);
        auto r = Solution().splitIntoFibonacci(s);
        bool e = bruteExists(s);
        if (e != !r.empty() || (e && !valid(s, r))) { ok = false; cout << "FAIL 842 brute " << s << "\n"; }
    }
    if (ok) cout << "OK 842\n";
}
