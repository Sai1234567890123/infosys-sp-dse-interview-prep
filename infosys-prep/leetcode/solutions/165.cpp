// LC 165 Compare Version Numbers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int compareVersion(string version1, string version2) {
        int i = 0, j = 0, n = version1.size(), m = version2.size();
        while (i < n || j < m) {                     // a finished string contributes 0
            long long a = 0, b = 0;
            while (i < n && version1[i] != '.') a = a * 10 + (version1[i++] - '0');  // leading zeros vanish
            while (j < m && version2[j] != '.') b = b * 10 + (version2[j++] - '0');
            if (a != b) return a < b ? -1 : 1;
            i++; j++;                                // skip the dots
        }
        return 0;
    }
};
// ---- tests ----
int brute(const string& a, const string& b) {
    auto split = [](const string& s) {
        vector<long long> v; string t; stringstream ss(s);
        while (getline(ss, t, '.')) v.push_back(stoll(t));
        return v;
    };
    auto x = split(a), y = split(b);
    size_t k = max(x.size(), y.size()); x.resize(k, 0); y.resize(k, 0);
    return x < y ? -1 : (x > y ? 1 : 0);
}
int main() {
    bool ok = true;
    auto chk = [&](string a, string b, int exp) {
        int got = Solution().compareVersion(a, b);
        if (got != exp) { ok = false; cout << "FAIL 165 " << a << " " << b << " got " << got << " exp " << exp << "\n"; }
    };
    chk("1.2", "1.10", -1); chk("1.01", "1.001", 0); chk("1.0", "1.0.0.0", 0);
    mt19937 rng(13);
    auto gen = [&]() {
        int parts = 1 + rng() % 4; string s;
        for (int p = 0; p < parts; p++) {
            if (p) s += '.';
            int len = 1 + rng() % 3;
            for (int k = 0; k < len; k++) s += char('0' + rng() % 3);
        }
        return s;
    };
    for (int it = 0; it < 500; it++) { string a = gen(), b = gen(); chk(a, b, brute(a, b)); }
    cout << (ok ? "OK 165" : "FAIL 165") << "\n";
}
