// LC 385 Mini Parser
#include <bits/stdc++.h>
using namespace std;
// Minimal NestedInteger so this file compiles on its own (LeetCode supplies the real one)
class NestedInteger {
    bool isInt = false; int value = 0; vector<NestedInteger> items;
public:
    NestedInteger() {}
    NestedInteger(int v) : isInt(true), value(v) {}
    bool isInteger() const { return isInt; }
    int getInteger() const { return value; }
    void setInteger(int v) { isInt = true; value = v; }
    void add(const NestedInteger& ni) { isInt = false; items.push_back(ni); }
    const vector<NestedInteger>& getList() const { return items; }
};
class Solution {
public:
    NestedInteger deserialize(string s) {
        if (s[0] != '[') return NestedInteger(stoi(s));      // a bare integer
        stack<NestedInteger> st;                    // lists that are still open
        int n = s.size();
        for (int i = 0; i < n; i++) {
            char c = s[i];
            if (c == '[') st.push(NestedInteger());              // open a new list
            else if (c == '-' || isdigit(c)) {
                int j = i;
                while (j < n && (s[j] == '-' || isdigit(s[j]))) j++;
                st.top().add(NestedInteger(stoi(s.substr(i, j - i))));   // number goes into the open list
                i = j - 1;
            } else if (c == ']') {
                NestedInteger done = st.top(); st.pop();
                if (st.empty()) return done;                     // outermost list closed
                st.top().add(done);                              // attach to its parent
            }
            // commas need no action
        }
        return NestedInteger();
    }
};
// ---- tests ----
string ser(const NestedInteger& x) {
    if (x.isInteger()) return to_string(x.getInteger());
    string r = "["; bool first = true;
    for (auto& y : x.getList()) { if (!first) r += ","; r += ser(y); first = false; }
    return r + "]";
}
mt19937 rng(73);
string gen(int depth) {                             // random valid serialization
    if (depth == 0 || rng() % 3 == 0) return to_string((int)(rng() % 2001) - 1000);
    int k = rng() % 4; string r = "[";
    for (int i = 0; i < k; i++) { if (i) r += ","; r += gen(depth - 1); }
    return r + "]";
}
int main() {
    bool ok = true;
    ok &= ser(Solution().deserialize("324")) == "324";
    ok &= ser(Solution().deserialize("[123,[456,[789]]]")) == "[123,[456,[789]]]";
    ok &= ser(Solution().deserialize("[]")) == "[]";
    ok &= ser(Solution().deserialize("-7")) == "-7";
    if (!ok) { cout << "FAIL 385 examples\n"; return 0; }
    for (int it = 0; it < 500; it++) {               // round trip: parse then print must give the same text
        string s = gen(4);
        if (ser(Solution().deserialize(s)) != s) { cout << "FAIL 385 random " << s << "\n"; return 0; }
    }
    cout << "OK 385\n";
}
