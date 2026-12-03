// LC 1807 Evaluate the Bracket Pairs of a String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string evaluate(string s, vector<vector<string>>& knowledge) {
        unordered_map<string, string> val;
        for (auto& kv : knowledge) val[kv[0]] = kv[1];
        string res, key;
        bool inside = false;                       // are we between '(' and ')'?
        for (char c : s) {
            if (c == '(') { inside = true; key.clear(); }
            else if (c == ')') {
                inside = false;
                auto it = val.find(key);
                res += (it == val.end()) ? "?" : it->second;   // unknown key -> "?"
            }
            else if (inside) key += c;
            else res += c;
        }
        return res;
    }
};
// ---- tests ----
string brute(string s, vector<vector<string>>& kn) {
    size_t p;
    string out;
    while ((p = s.find('(')) != string::npos) {
        size_t q = s.find(')', p);
        string key = s.substr(p + 1, q - p - 1), v = "?";
        for (auto& kv : kn) if (kv[0] == key) v = kv[1];
        out += s.substr(0, p) + v; s = s.substr(q + 1);
    }
    return out + s;
}
int main() {
    bool ok = true;
    { vector<vector<string>> k{{"name","bob"},{"age","two"}}; ok &= Solution().evaluate("(name)is(age)yearsold", k) == "bobistwoyearsold"; }
    { vector<vector<string>> k{{"a","b"}}; ok &= Solution().evaluate("hi(name)", k) == "hi?"; }
    { vector<vector<string>> k{{"a","yes"}}; ok &= Solution().evaluate("(a)(a)(a)aaa", k) == "yesyesyesaaa"; }
    mt19937 rng(89);
    for (int it = 0; it < 300 && ok; it++) {
        vector<vector<string>> k{{"a","x"},{"ab","yy"},{"b","zzz"}};
        string s; int parts = 1 + rng() % 5;
        for (int i = 0; i < parts; i++) {
            if (rng() % 2) { string key(1 + rng() % 2, 'a'); for (auto& c : key) c = 'a' + rng() % 3; s += "(" + key + ")"; }
            else s += string(1 + rng() % 3, 'a' + rng() % 3);
        }
        if (Solution().evaluate(s, k) != brute(s, k)) { ok = false; cout << "FAIL 1807 " << s << "\n"; }
    }
    cout << (ok ? "OK 1807" : "FAIL 1807") << "\n";
}
