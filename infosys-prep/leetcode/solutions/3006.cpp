// LC 3006 Find Beautiful Indices in the Given Array I
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> occ(const string &s, const string &p) {   // all start positions of p in s
        vector<int> res;
        for (size_t pos = s.find(p); pos != string::npos; pos = s.find(p, pos + 1)) res.push_back(pos);
        return res;
    }
public:
    vector<int> beautifulIndices(string s, string a, string b, int k) {
        vector<int> A = occ(s, a), B = occ(s, b), res;   // both lists are sorted
        size_t j = 0;
        for (int i : A) {
            while (j < B.size() && B[j] < i - k) j++;     // skip b-positions too far to the left
            if (j < B.size() && B[j] <= i + k) res.push_back(i);  // nearest remaining one is within k
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(const string &s, const string &a, const string &b, int k) {
    vector<int> r; int n = s.size();
    for (int i = 0; i + (int)a.size() <= n; i++) if (s.compare(i, a.size(), a) == 0)
        for (int j = 0; j + (int)b.size() <= n; j++) if (s.compare(j, b.size(), b) == 0 && abs(i - j) <= k) { r.push_back(i); break; }
    return r;
}
int main() {
    bool ok = true;
    ok &= Solution().beautifulIndices("isawsquirrelnearmysquirrelhouseohmy", "my", "squirrel", 15) == vector<int>{16,33};
    ok &= Solution().beautifulIndices("abcd", "a", "a", 4) == vector<int>{0};
    mt19937 rng(3006);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 15; string s, a, b; for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        int la = 1 + rng() % 2, lb = 1 + rng() % 2;
        for (int i = 0; i < la; i++) a += char('a' + rng() % 2);
        for (int i = 0; i < lb; i++) b += char('a' + rng() % 2);
        int k = 1 + rng() % n;
        if (Solution().beautifulIndices(s, a, b, k) != brute(s, a, b, k)) { ok = false; cout << "FAIL 3006 brute\n"; }
    }
    cout << (ok ? "OK 3006" : "FAIL 3006") << "\n";
}
