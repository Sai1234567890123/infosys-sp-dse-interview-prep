// LC 726 Number of Atoms
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string countOfAtoms(string formula) {
        int i = 0, n = formula.size();
        auto readNum = [&]() {                         // count after an atom or ')' (default 1)
            if (i >= n || !isdigit(formula[i])) return 1;
            int v = 0;
            while (i < n && isdigit(formula[i])) v = v * 10 + (formula[i++] - '0');
            return v;
        };
        vector<map<string, long long>> st(1);          // stack of counts, one map per open '('
        while (i < n) {
            char c = formula[i];
            if (c == '(') { st.push_back({}); i++; }
            else if (c == ')') {
                i++;
                int mult = readNum();
                auto top = st.back(); st.pop_back();
                for (auto& [atom, cnt] : top) st.back()[atom] += cnt * mult;   // multiply group and merge
            } else {
                string atom(1, formula[i++]);          // uppercase letter + following lowercase letters
                while (i < n && islower(formula[i])) atom += formula[i++];
                st.back()[atom] += readNum();
            }
        }
        string res;
        for (auto& [atom, cnt] : st.back()) {          // map keeps atoms in sorted order
            res += atom;
            if (cnt > 1) res += to_string(cnt);
        }
        return res;
    }
};
// ---- tests ----
// reference: recursive-descent parser (different method from the stack above)
struct Ref {
    string s; size_t i = 0;
    long long num() { if (i >= s.size() || !isdigit(s[i])) return 1; long long v = 0; while (i < s.size() && isdigit(s[i])) v = v * 10 + (s[i++] - '0'); return v; }
    map<string, long long> group() {
        map<string, long long> c;
        while (i < s.size() && s[i] != ')') {
            if (s[i] == '(') { i++; auto g = group(); i++; long long m = num(); for (auto& [k, v] : g) c[k] += v * m; }
            else { string a(1, s[i++]); while (i < s.size() && islower(s[i])) a += s[i++]; c[a] += num(); }
        }
        return c;
    }
    string run(string f) { s = f; i = 0; string r; for (auto& [k, v] : group()) { r += k; if (v > 1) r += to_string(v); } return r; }
};
string gen(mt19937& rng, int depth) {
    static const vector<string> atoms{"H", "He", "O", "Mg", "N", "Be"};
    string f; int parts = 1 + rng() % 3;
    for (int p = 0; p < parts; p++) {
        if (depth < 3 && rng() % 3 == 0) f += "(" + gen(rng, depth + 1) + ")";
        else f += atoms[rng() % atoms.size()];
        int c = rng() % 4; if (c >= 2) f += to_string(c);
    }
    return f;
}
int main() {
    bool ok = true;
    ok &= Solution().countOfAtoms("H2O") == "H2O";
    ok &= Solution().countOfAtoms("Mg(OH)2") == "H2MgO2";
    ok &= Solution().countOfAtoms("K4(ON(SO3)2)2") == "K4N2O14S4";
    ok &= Solution().countOfAtoms("((N42)24(OB40Li30CHe3O48LiNN26)33(C12Li48N30H13HBe31)21(BHN30Li26BCBe47N40)15(H5)16)14")
          == "B18900Be18984C4200H5446He1386Li33894N50106O22638";
    mt19937 rng(109);
    for (int it = 0; it < 500 && ok; it++) {
        string f = gen(rng, 0);
        if (Solution().countOfAtoms(f) != Ref().run(f)) { ok = false; cout << "mismatch " << f << "\n"; }
    }
    cout << (ok ? "OK 726" : "FAIL 726") << "\n";
}
