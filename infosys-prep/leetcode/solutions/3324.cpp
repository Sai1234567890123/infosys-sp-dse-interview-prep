// LC 3324 Find the Sequence of Strings Appeared on the Screen
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> stringSequence(string target) {
        vector<string> res;
        string cur;
        for (char ch : target) {
            cur += 'a';                         // key 1: append 'a'
            res.push_back(cur);
            while (cur.back() != ch) {          // key 2: bump the last letter until it matches
                cur.back()++;
                res.push_back(cur);
            }
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().stringSequence("abc") == vector<string>({"a","aa","ab","aba","abb","abc"});
    ok &= Solution().stringSequence("he") == vector<string>({"a","b","c","d","e","f","g","h","ha","hb","hc","hd","he"});
    cout << (ok ? "OK 3324" : "FAIL 3324") << "\n";
}
