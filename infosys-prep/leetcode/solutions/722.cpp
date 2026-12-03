// LC 722 Remove Comments
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> removeComments(vector<string>& source) {
        vector<string> res;
        string cur;                            // current output line (may span lines inside a block)
        bool inBlock = false;
        for (auto& line : source) {
            int n = line.size();
            for (int i = 0; i < n; i++) {
                if (inBlock) {
                    if (i + 1 < n && line[i] == '*' && line[i + 1] == '/') { inBlock = false; i++; }
                } else if (i + 1 < n && line[i] == '/' && line[i + 1] == '*') {
                    inBlock = true; i++;       // skip both chars so "/*/" is not a close
                } else if (i + 1 < n && line[i] == '/' && line[i + 1] == '/') {
                    break;                     // rest of line is a comment
                } else cur += line[i];
            }
            if (!inBlock && !cur.empty()) { res.push_back(cur); cur.clear(); }
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    vector<string> a = {"/*Test program */", "int main()", "{ ", "  // variable declaration ", "int a, b, c;", "/* This is a test", "   multiline  ", "   comment for ", "   testing */", "a = b + c;", "}"};
    ok &= s.removeComments(a) == vector<string>({"int main()","{ ","  ","int a, b, c;","a = b + c;","}"});
    vector<string> b = {"a/*comment", "line", "more_comment*/b"};
    ok &= s.removeComments(b) == vector<string>({"ab"});
    vector<string> c = {"a/*/b//*c","blank","d*/e*//f"};
    ok &= s.removeComments(c) == vector<string>({"ae*"});
    cout << (ok ? "OK 722" : "FAIL 722") << endl;
}
