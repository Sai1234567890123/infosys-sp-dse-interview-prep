// LC 71 Simplify Path
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string simplifyPath(string path) {
        vector<string> st;                         // directory names on the current path
        stringstream ss(path);
        string part;
        while (getline(ss, part, '/')) {           // split on '/', empty parts come from "//"
            if (part.empty() || part == ".") continue;
            if (part == "..") { if (!st.empty()) st.pop_back(); }   // go up, but never above root
            else st.push_back(part);                // any other name, including "..."
        }
        string res;
        for (auto& d : st) res += "/" + d;
        return res.empty() ? "/" : res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().simplifyPath("/home/") == "/home";
    ok &= Solution().simplifyPath("/home//foo/") == "/home/foo";
    ok &= Solution().simplifyPath("/home/user/Documents/../Pictures") == "/home/user/Pictures";
    ok &= Solution().simplifyPath("/../") == "/";
    ok &= Solution().simplifyPath("/.../a/../b/c/../d/./") == "/.../b/d";
    cout << (ok ? "OK 71" : "FAIL 71") << "\n";
}
