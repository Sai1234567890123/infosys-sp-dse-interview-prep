// LC 150 Evaluate Reverse Polish Notation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        vector<long long> st;                        // operand stack
        for (const string& t : tokens) {
            if (t.size() == 1 && string("+-*/").find(t[0]) != string::npos) {
                long long b = st.back(); st.pop_back();  // right operand is on top
                long long a = st.back(); st.pop_back();
                if (t == "+") st.push_back(a + b);
                else if (t == "-") st.push_back(a - b);
                else if (t == "*") st.push_back(a * b);
                else st.push_back(a / b);            // C++ '/' truncates toward zero, as required
            } else {
                st.push_back(stoll(t));              // a number (may be negative, like "-11")
            }
        }
        return (int)st.back();
    }
};
// ---- tests ----
// brute: build a random expression tree, evaluate it recursively, emit it in postorder
mt19937 rng(150);
struct E { int op; long long v; E *l, *r; };   // op: 0 = number, 1..4 = + - * /
long long evalTree(E* e) {
    if (!e->op) return e->v;
    long long a = evalTree(e->l), b = evalTree(e->r);
    if (e->op == 1) return a + b;
    if (e->op == 2) return a - b;
    if (e->op == 3) return a * b;
    return a / b;
}
E* gen(int depth) {
    E* e = new E{0, 0, nullptr, nullptr};
    if (depth == 0 || rng() % 3 == 0) { e->v = (int)(rng() % 41) - 20; return e; }
    e->op = 1 + rng() % 4; e->l = gen(depth - 1); e->r = gen(depth - 1);
    if (e->op == 4) while (evalTree(e->r) == 0) e->r = gen(depth - 1);   // avoid division by zero
    return e;
}
void post(E* e, vector<string>& out) {
    if (!e->op) { out.push_back(to_string(e->v)); return; }
    post(e->l, out); post(e->r, out); out.push_back(string(1, "+-*/"[e->op - 1]));
}
int main() {
    bool ok = true;
    auto check = [&](vector<string> t, int exp, const char* name) {
        int r = Solution().evalRPN(t); if (r != exp) { ok = false; cout << name << " got " << r << "\n"; }
    };
    check({"2","1","+","3","*"}, 9, "ex1");
    check({"4","13","5","/","+"}, 6, "ex2");
    check({"10","6","9","3","+","-11","*","/","*","17","+","5","+"}, 22, "ex3");
    for (int it = 0; it < 500 && ok; it++) {
        E* e = gen(4); vector<string> t; post(e, t);
        check(t, (int)evalTree(e), "brute");
    }
    cout << (ok ? "OK 150" : "FAIL 150") << "\n";
}
