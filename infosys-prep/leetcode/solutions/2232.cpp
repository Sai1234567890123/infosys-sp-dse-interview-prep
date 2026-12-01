// LC 2232 Minimize Result by Adding Parentheses to Expression
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string minimizeResult(string expression) {
        int p = expression.find('+');
        string A = expression.substr(0, p), B = expression.substr(p + 1);
        long long best = LLONG_MAX; string ans;
        for (int i = 0; i < (int)A.size(); i++) {           // '(' goes before A[i]
            for (int j = 1; j <= (int)B.size(); j++) {      // ')' goes after B[j-1]
                long long lm = i ? stoll(A.substr(0, i)) : 1;              // left multiplier
                long long rm = j < (int)B.size() ? stoll(B.substr(j)) : 1; // right multiplier
                long long v = lm * (stoll(A.substr(i)) + stoll(B.substr(0, j))) * rm;
                if (v < best) {
                    best = v;
                    ans = A.substr(0, i) + "(" + A.substr(i) + "+" + B.substr(0, j) + ")" + B.substr(j);
                }
            }
        }
        return ans;
    }
};
// ---- tests ----
long long evalP(const string& s) {   // value of "a(b+c)d"
    int l = s.find('('), r = s.find(')'), p = s.find('+');
    long long a = l ? stoll(s.substr(0, l)) : 1, d = r + 1 < (int)s.size() ? stoll(s.substr(r + 1)) : 1;
    return a * (stoll(s.substr(l + 1, p - l - 1)) + stoll(s.substr(p + 1, r - p - 1))) * d;
}
int main() {
    Solution sol; bool ok = true;
    vector<pair<string,string>> t = {{"247+38","2(47+38)"},{"12+34","1(2+3)4"},{"999+999","(999+999)"}};
    for (auto& [e, x] : t) { string r = sol.minimizeResult(e); if (evalP(r) != evalP(x)) { ok = false; cout << "FAIL 2232 " << e << " " << r << "\n"; } }
    if (ok) puts("OK 2232");
}
