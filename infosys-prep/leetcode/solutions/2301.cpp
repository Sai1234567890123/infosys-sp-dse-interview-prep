// LC 2301 Match Substring After Replacement
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool can[128][128] = {};                  // can[a][b]: char a of sub may become b
        for (auto& m : mappings) can[(int)m[0]][(int)m[1]] = true;
        int n = s.size(), m = sub.size();
        for (int st = 0; st + m <= n; st++) {     // try every alignment
            bool okk = true;
            for (int j = 0; j < m && okk; j++) {
                char a = sub[j], b = s[st + j];
                if (a != b && !can[(int)a][(int)b]) okk = false;
            }
            if (okk) return true;
        }
        return false;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<vector<char>> m1 = {{'e','3'},{'t','7'},{'t','8'}}, m2 = {{'o','0'}}, m3 = {{'e','3'},{'t','7'},{'t','8'},{'d','b'},{'p','b'}};
    ok &= sol.matchReplacement("fool3e7bar", "leet", m1) == true;
    ok &= sol.matchReplacement("fooleetbar", "f00l", m2) == false;
    ok &= sol.matchReplacement("Fool33tbaR", "leetd", m3) == true;
    puts(ok ? "OK 2301" : "FAIL 2301");
}
