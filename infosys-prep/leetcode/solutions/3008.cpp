// LC 3008 Find Beautiful Indices in the Given Array II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // KMP: all start positions of p in s
    vector<int> occ(const string& s, const string& p) {
        int m = p.size();
        vector<int> fail(m, 0), res;
        for (int i = 1, k = 0; i < m; i++) {
            while (k && p[i] != p[k]) k = fail[k - 1];
            if (p[i] == p[k]) k++;
            fail[i] = k;
        }
        for (int i = 0, k = 0; i < (int)s.size(); i++) {
            while (k && s[i] != p[k]) k = fail[k - 1];
            if (s[i] == p[k]) k++;
            if (k == m) { res.push_back(i - m + 1); k = fail[k - 1]; }
        }
        return res;
    }
public:
    vector<int> beautifulIndices(string s, string a, string b, int k) {
        vector<int> A = occ(s, a), B = occ(s, b), res;
        size_t j = 0;
        for (int i : A) {
            while (j < B.size() && B[j] < i - k) j++;      // skip b-starts that are too far left
            if (j < B.size() && B[j] <= i + k) res.push_back(i);  // nearest remaining one is within k
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(const string& s, const string& a, const string& b, int k) {
    vector<int> res; int n = s.size();
    for (int i = 0; i + (int)a.size() <= n; i++) if (s.compare(i, a.size(), a) == 0) {
        bool f = false;
        for (int j = 0; j + (int)b.size() <= n; j++) if (s.compare(j, b.size(), b) == 0 && abs(i - j) <= k) f = true;
        if (f) res.push_back(i);
    }
    return res;
}
int main() {
    bool ok = true;
    if (Solution().beautifulIndices("isawsquirrelnearmysquirrelhouseohmy", "my", "squirrel", 15) != vector<int>{16,33}) { ok = false; cout << "FAIL 3008 ex1\n"; }
    if (Solution().beautifulIndices("abcd", "a", "a", 4) != vector<int>{0}) { ok = false; cout << "FAIL 3008 ex2\n"; }
    mt19937 rng(8);
    for (int t = 0; t < 1000 && ok; t++) {
        int n = rng() % 15 + 1; string s, a, b;
        for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        int la = rng() % 3 + 1, lb = rng() % 3 + 1;
        for (int i = 0; i < la; i++) a += char('a' + rng() % 2);
        for (int i = 0; i < lb; i++) b += char('a' + rng() % 2);
        int k = rng() % n + 1;
        if (brute(s, a, b, k) != Solution().beautifulIndices(s, a, b, k)) { ok = false; cout << "FAIL 3008 brute\n"; }
    }
    if (ok) cout << "OK 3008\n";
}
