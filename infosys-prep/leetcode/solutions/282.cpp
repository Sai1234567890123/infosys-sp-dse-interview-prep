// LC 282 Expression Add Operators
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<string> res;
    string num;
    long long target;
    // value = value of the expression so far; last = last term (to undo it when we multiply)
    void go(int pos, string expr, long long value, long long last) {
        if (pos == (int)num.size()) {
            if (value == target) res.push_back(expr);
            return;
        }
        long long cur = 0;
        for (int end = pos; end < (int)num.size(); end++) {
            if (end > pos && num[pos] == '0') break;  // no operand with a leading zero
            cur = cur * 10 + (num[end] - '0');
            string s = num.substr(pos, end - pos + 1);
            if (pos == 0) { go(end + 1, s, cur, cur); continue; }   // first operand, no operator
            go(end + 1, expr + "+" + s, value + cur, cur);
            go(end + 1, expr + "-" + s, value - cur, -cur);
            // '*' binds tighter: replace the last term by last * cur
            go(end + 1, expr + "*" + s, value - last + last * cur, last * cur);
        }
    }
public:
    vector<string> addOperators(string num, int target) {
        this->num = num; this->target = target;
        res.clear();
        go(0, "", 0, 0);
        return res;
    }
};
// ---- tests ----
long long evalExpr(const string& e) {                 // + - * with precedence
    long long total = 0, term = 0, numv = 0; char op = '+'; bool first = true;
    for (size_t i = 0; i <= e.size(); i++) {
        if (i < e.size() && isdigit(e[i])) { numv = numv * 10 + (e[i] - '0'); continue; }
        if (op == '*') term *= numv;
        else { if (!first) total += term; term = (op == '-') ? -numv : numv; }
        first = false;
        if (i < e.size()) op = e[i];
        numv = 0;
    }
    return total + term;
}
vector<string> brute(string num, long long target) {
    int n = num.size(), slots = n - 1; vector<string> out;
    long long total = 1; for (int i = 0; i < slots; i++) total *= 4;
    for (long long code = 0; code < total; code++) {
        string e; long long c = code; e += num[0];
        for (int i = 1; i < n; i++) { int o = c % 4; c /= 4; if (o) e += "+-*"[o - 1]; e += num[i]; }
        bool ok = true;                               // check leading zeros
        for (size_t i = 0; i < e.size(); i++)
            if (e[i] == '0' && (i == 0 || !isdigit(e[i - 1])) && i + 1 < e.size() && isdigit(e[i + 1])) ok = false;
        if (ok && evalExpr(e) == target) out.push_back(e);
    }
    return out;
}
int main() {
    bool good = true;
    auto check = [&](string num, int t, vector<string> exp) {
        auto got = Solution().addOperators(num, t);
        sort(got.begin(), got.end()); sort(exp.begin(), exp.end());
        if (got != exp) { good = false; printf("FAIL 282 %s %d got %d exp %d\n", num.c_str(), t, (int)got.size(), (int)exp.size()); }
    };
    check("123", 6, {"1*2*3","1+2+3"});
    check("232", 8, {"2*3+2","2+3*2"});
    check("3456237490", 9191, {});
    check("105", 5, {"1*0+5","10-5"});
    check("00", 0, {"0*0","0+0","0-0"});
    mt19937 rng(48);
    for (int t = 0; t < 300 && good; t++) {
        int n = 1 + rng() % 7; string s(n, '0');
        for (auto& ch : s) ch = '0' + rng() % (rng() % 3 ? 10 : 3);
        long long target = (int)(rng() % 41) - 20;
        if (rng() % 2) target = stoll(s.substr(0, min(n, 3)));
        check(s, (int)target, brute(s, target));
    }
    if (good) puts("OK 282");
}
