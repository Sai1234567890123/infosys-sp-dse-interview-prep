// LC 2109 Adding Spaces to a String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string addSpaces(string s, vector<int>& spaces) {
        string res;
        res.reserve(s.size() + spaces.size());
        size_t j = 0;   // next space position to insert
        for (size_t i = 0; i < s.size(); i++) {
            if (j < spaces.size() && spaces[j] == (int)i) { res += ' '; j++; }
            res += s[i];
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> sp{8,13,15}; if (Solution().addSpaces("LeetcodeHelpsMeLearn", sp) != "Leetcode Helps Me Learn") { ok = false; cout << "FAIL 2109 ex1\n"; } }
    { vector<int> sp{1,5,7,9}; if (Solution().addSpaces("icodeinpython", sp) != "i code in py thon") { ok = false; cout << "FAIL 2109 ex2\n"; } }
    { vector<int> sp{0,1,2,3,4,5,6}; if (Solution().addSpaces("spacing", sp) != " s p a c i n g") { ok = false; cout << "FAIL 2109 ex3\n"; } }
    if (ok) cout << "OK 2109\n";
}
