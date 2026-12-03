// LC 640 Solve the Equation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    // Parse one side into (coefficient of x, constant).
    pair<int,int> parse(const string& s) {
        int cx = 0, cst = 0, i = 0, n = s.size();
        while (i < n) {
            int sign = 1;
            if (s[i] == '+' || s[i] == '-') { sign = (s[i] == '-') ? -1 : 1; i++; }
            int val = 0; bool hasNum = false;
            while (i < n && isdigit(s[i])) { val = val * 10 + (s[i++] - '0'); hasNum = true; }
            if (i < n && s[i] == 'x') { cx += sign * (hasNum ? val : 1); i++; } // bare "x" means 1x; "0x" means 0
            else cst += sign * val;
        }
        return {cx, cst};
    }
    string solveEquation(string equation) {
        int eq = equation.find('=');
        auto [a1, b1] = parse(equation.substr(0, eq));
        auto [a2, b2] = parse(equation.substr(eq + 1));
        int a = a1 - a2, b = b2 - b1;        // a*x = b
        if (a == 0) return b == 0 ? "Infinite solutions" : "No solution";
        return "x=" + to_string(b / a);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<pair<string,string>> ex = {{"x+5-3+x=6+x-2","x=2"},{"x=x","Infinite solutions"},{"2x=x","x=0"},
        {"x=x+2","No solution"},{"-x=-1","x=1"},{"0x=0","Infinite solutions"},{"2x+3x-6x=x+2","x=-1"},{"3x=33+22+11","x=22"}};
    for (auto& [q, e] : ex) if (Solution().solveEquation(q) != e) { ok = false; cout << "FAIL 640 " << q << "\n"; }
    if (ok) cout << "OK 640\n";
}
