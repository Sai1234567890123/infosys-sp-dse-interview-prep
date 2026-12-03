// LC 770 Basic Calculator IV
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // polynomial: sorted list of variable names (a monomial) -> coefficient; {} is the constant term
    typedef map<vector<string>, long long> Poly;
    vector<string> tok;
    size_t pos;
    unordered_map<string, int> val;

    Poly add(Poly a, const Poly& b, int sign) {
        for (auto &[k, c] : b) a[k] += sign * c;
        return a;
    }
    Poly mul(const Poly& a, const Poly& b) {
        Poly r;
        for (auto &[ka, ca] : a)
            for (auto &[kb, cb] : b) {
                vector<string> k = ka;
                k.insert(k.end(), kb.begin(), kb.end());
                sort(k.begin(), k.end());          // keep variables sorted inside a monomial
                r[k] += ca * cb;
            }
        return r;
    }
    // grammar: expr = term {(+|-) term}, term = factor {* factor}, factor = num | var | ( expr )
    Poly expr() {
        Poly r = term();
        while (pos < tok.size() && (tok[pos] == "+" || tok[pos] == "-")) {
            int sign = tok[pos++] == "+" ? 1 : -1;
            r = add(r, term(), sign);
        }
        return r;
    }
    Poly term() {
        Poly r = factor();
        while (pos < tok.size() && tok[pos] == "*") { pos++; r = mul(r, factor()); }
        return r;
    }
    Poly factor() {
        string t = tok[pos++];
        if (t == "(") { Poly r = expr(); pos++; return r; }   // skip ')'
        Poly r;
        if (isdigit(t[0])) r[{}] = stoll(t);
        else if (val.count(t)) r[{}] = val[t];                 // known variable -> constant
        else r[{t}] = 1;
        return r;
    }
public:
    vector<string> basicCalculatorIV(string expression, vector<string>& evalvars, vector<int>& evalints) {
        val.clear();
        for (size_t i = 0; i < evalvars.size(); i++) val[evalvars[i]] = evalints[i];
        tok.clear(); pos = 0;
        for (size_t i = 0; i < expression.size();) {         // split into tokens
            char c = expression[i];
            if (c == ' ') { i++; continue; }
            if (isalnum(c)) {
                size_t j = i; while (j < expression.size() && isalnum(expression[j])) j++;
                tok.push_back(expression.substr(i, j - i)); i = j;
            } else { tok.push_back(string(1, c)); i++; }
        }
        Poly p = expr();
        vector<pair<vector<string>, long long>> terms;
        for (auto &[k, c] : p) if (c != 0) terms.push_back({k, c});
        // higher degree first, ties by the variable list in lexicographic order
        sort(terms.begin(), terms.end(), [](auto& x, auto& y) {
            if (x.first.size() != y.first.size()) return x.first.size() > y.first.size();
            return x.first < y.first;
        });
        vector<string> res;
        for (auto &[k, c] : terms) {
            string s = to_string(c);
            for (auto &v : k) s += "*" + v;
            res.push_back(s);
        }
        return res;
    }
};
// ---- tests ----
// brute: evaluate the expression numerically and compare with the returned polynomial at random points
struct Eval {
    vector<string> t; size_t p = 0; map<string, long long> v;
    long long e() { long long r = f2(); while (p < t.size() && (t[p] == "+" || t[p] == "-")) { bool plus = t[p++] == "+"; long long x = f2(); r = plus ? r + x : r - x; } return r; }
    long long f2() { long long r = f1(); while (p < t.size() && t[p] == "*") { p++; r *= f1(); } return r; }
    long long f1() { string s = t[p++]; if (s == "(") { long long r = e(); p++; return r; } if (isdigit(s[0])) return stoll(s); return v[s]; }
};
vector<string> toks(const string& ex) {
    vector<string> t;
    for (size_t i = 0; i < ex.size();) {
        if (ex[i] == ' ') { i++; continue; }
        if (isalnum(ex[i])) { size_t j = i; while (j < ex.size() && isalnum(ex[j])) j++; t.push_back(ex.substr(i, j - i)); i = j; }
        else t.push_back(string(1, ex[i++]));
    }
    return t;
}
long long evalOut(const vector<string>& out, map<string, long long>& v, bool& wellFormed) {
    long long s = 0; size_t prevDeg = 1000; vector<string> prevVars;
    for (auto &term : out) {
        stringstream ss(term); string part; vector<string> parts;
        while (getline(ss, part, '*')) parts.push_back(part);
        long long x = stoll(parts[0]); if (x == 0) wellFormed = false;
        vector<string> vars(parts.begin() + 1, parts.end());
        if (!is_sorted(vars.begin(), vars.end())) wellFormed = false;
        if (vars.size() > prevDeg || (vars.size() == prevDeg && !(prevVars < vars))) wellFormed = false;
        prevDeg = vars.size(); prevVars = vars;
        for (auto &w : vars) x *= v[w];
        s += x;
    }
    return s;
}
int main() {
    bool ok = true;
    { vector<string> ev{"e"}; vector<int> ei{1}; if (Solution().basicCalculatorIV("e + 8 - a + 5", ev, ei) != vector<string>{"-1*a","14"}) ok = false; }
    { vector<string> ev{"e","temperature"}; vector<int> ei{1,12}; if (Solution().basicCalculatorIV("e - 8 + temperature - pressure", ev, ei) != vector<string>{"-1*pressure","5"}) ok = false; }
    { vector<string> ev; vector<int> ei; if (Solution().basicCalculatorIV("(e + 8) * (e - 8)", ev, ei) != vector<string>{"1*e*e","-64"}) ok = false; }
    { vector<string> ev; vector<int> ei; if (!Solution().basicCalculatorIV("7 - 7", ev, ei).empty()) ok = false; }
    { vector<string> ev; vector<int> ei; if (Solution().basicCalculatorIV("a * b * c + b * a * c * 4", ev, ei) != vector<string>{"5*a*b*c"}) ok = false; }
    mt19937 rng(43);
    vector<string> names{"a", "b", "cc", "x"};
    function<string(int)> gen = [&](int d) -> string {
        int k = rng() % (d > 0 ? 4 : 2);
        if (k == 0) return to_string(rng() % 10);
        if (k == 1) return names[rng() % 4];
        if (k == 2) return "(" + gen(d - 1) + ")";
        const char* ops[] = {" + ", " - ", " * "};
        return gen(d - 1) + ops[rng() % 3] + gen(d - 1);
    };
    for (int it = 0; it < 400 && ok; it++) {
        string ex = gen(4);
        vector<string> ev; vector<int> ei;
        if (rng() % 2) { ev.push_back("x"); ei.push_back((int)(rng() % 7) - 3); }
        auto out = Solution().basicCalculatorIV(ex, ev, ei);
        for (int tr = 0; tr < 5 && ok; tr++) {
            map<string, long long> v; for (auto &nm : names) v[nm] = (int)(rng() % 9) - 4;
            if (!ev.empty()) v["x"] = ei[0];
            Eval E; E.t = toks(ex); E.v = v;
            bool wf = true;
            if (E.e() != evalOut(out, v, wf) || !wf) { ok = false; cout << "mismatch on " << ex << "\n"; }
        }
    }
    cout << (ok ? "OK 770" : "FAIL 770") << "\n";
}
