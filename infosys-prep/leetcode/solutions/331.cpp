// LC 331 Verify Preorder Serialization of a Binary Tree
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isValidSerialization(string preorder) {
        // slots = number of empty child positions waiting to be filled; the root needs 1
        int slots = 1;
        stringstream ss(preorder);
        string tok;
        while (getline(ss, tok, ',')) {
            if (slots == 0) return false;          // tree already complete, extra token
            slots--;                               // this token fills one slot
            if (tok != "#") slots += 2;            // a real node opens two child slots
        }
        return slots == 0;                         // every slot filled exactly
    }
};
// ---- tests ----
bool parse(const vector<string>& t, size_t& i) {   // recursive preorder parser
    if (i >= t.size()) return false;
    if (t[i++] == "#") return true;
    return parse(t, i) && parse(t, i);
}
int main() {
    bool ok = true;
    vector<string> in = {"9,3,4,#,#,1,#,#,2,#,6,#,#","1,#","9,#,#,1"}; vector<bool> out = {true,false,false};
    for (int i = 0; i < 3; i++) if (Solution().isValidSerialization(in[i]) != out[i]) { ok = false; cout << "FAIL 331 ex" << i + 1 << "\n"; }
    mt19937 rng(331);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 12 + 1; vector<string> t(n); string s;
        for (int i = 0; i < n; i++) { t[i] = rng() % 2 ? "#" : to_string(rng() % 101); s += (i ? "," : "") + t[i]; }
        size_t pos = 0; bool e = parse(t, pos) && pos == t.size();
        if (Solution().isValidSerialization(s) != e) { ok = false; cout << "FAIL 331 brute " << s << "\n"; }
    }
    if (ok) cout << "OK 331\n";
}
