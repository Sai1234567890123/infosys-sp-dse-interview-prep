// LC 2390 Removing Stars From a String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string removeStars(string s) {
        string res;   // used as a stack
        for (char c : s) {
            if (c == '*') res.pop_back();   // a star deletes the closest kept character on its left
            else res.push_back(c);
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().removeStars("leet**cod*e") != "lecoe") { ok = false; cout << "FAIL 2390 ex1\n"; }
    if (Solution().removeStars("erase*****") != "") { ok = false; cout << "FAIL 2390 ex2\n"; }
    if (ok) cout << "OK 2390\n";
}
