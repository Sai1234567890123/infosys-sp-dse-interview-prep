// LC 784 Letter Case Permutation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> res;
    void go(string& s, int i) {
        if (i == (int)s.size()) { res.push_back(s); return; }
        go(s, i + 1);                         // keep character as is
        if (isalpha(s[i])) {
            s[i] ^= 32;                       // flip case ('a' ^ 32 == 'A')
            go(s, i + 1);
            s[i] ^= 32;                       // undo
        }
    }
    vector<string> letterCasePermutation(string s) {
        res.clear();
        go(s, 0);
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto a = Solution().letterCasePermutation("a1b2"); sort(a.begin(), a.end());
    vector<string> ea = {"a1b2","a1B2","A1b2","A1B2"}; sort(ea.begin(), ea.end());
    if (a != ea) { ok = false; cout << "FAIL 784 ex1\n"; }
    auto b = Solution().letterCasePermutation("3z4"); sort(b.begin(), b.end());
    vector<string> eb = {"3z4","3Z4"}; sort(eb.begin(), eb.end());
    if (b != eb) { ok = false; cout << "FAIL 784 ex2\n"; }
    if (ok) cout << "OK 784\n";
}
