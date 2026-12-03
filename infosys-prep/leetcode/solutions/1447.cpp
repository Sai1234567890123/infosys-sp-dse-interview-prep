// LC 1447 Simplified Fractions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> simplifiedFractions(int n) {
        vector<string> res;
        for (int den = 2; den <= n; den++)
            for (int num = 1; num < den; num++)
                if (__gcd(num, den) == 1)          // already in lowest terms -> counted exactly once
                    res.push_back(to_string(num) + "/" + to_string(den));
        return res;
    }
};
// ---- tests ----
vector<string> brute(int n) {
    set<string> s;
    for (int d = 2; d <= n; d++) for (int a = 1; a < d; a++) { int g = __gcd(a, d); s.insert(to_string(a / g) + "/" + to_string(d / g)); }
    return vector<string>(s.begin(), s.end());
}
bool same(vector<string> a, vector<string> b) { sort(a.begin(), a.end()); sort(b.begin(), b.end()); return a == b; }
int main() {
    bool ok = true;
    ok &= same(Solution().simplifiedFractions(2), {"1/2"});
    ok &= same(Solution().simplifiedFractions(3), {"1/2","1/3","2/3"});
    ok &= same(Solution().simplifiedFractions(4), {"1/2","1/3","1/4","2/3","3/4"});
    for (int n = 1; n <= 100 && ok; n++) ok &= same(Solution().simplifiedFractions(n), brute(n));
    cout << (ok ? "OK 1447" : "FAIL 1447") << "\n";
}
