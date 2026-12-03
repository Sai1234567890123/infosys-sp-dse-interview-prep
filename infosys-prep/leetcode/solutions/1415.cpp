// LC 1415 The k-th Lexicographical String of All Happy Strings of Length n
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string getHappyString(int n, int k) {
        int total = 3 << (n - 1);            // 3 choices first, 2 after each
        if (k > total) return "";
        k--;                                  // 0-indexed rank
        string s;
        for (int i = 0; i < n; i++) {
            int block = 1 << (n - 1 - i);     // strings per choice at this position
            for (char c = 'a'; c <= 'c'; c++) {
                if (!s.empty() && s.back() == c) continue;
                if (k < block) { s += c; break; }
                k -= block;                   // skip this whole block
            }
        }
        return s;
    }
};
// ---- tests ----
void gen(int n, string& cur, vector<string>& out) {
    if ((int)cur.size() == n) { out.push_back(cur); return; }
    for (char c = 'a'; c <= 'c'; c++) if (cur.empty() || cur.back() != c) { cur += c; gen(n, cur, out); cur.pop_back(); }
}
int main() {
    bool ok = true;
    Solution s;
    ok &= s.getHappyString(1, 3) == "c";
    ok &= s.getHappyString(1, 4) == "";
    ok &= s.getHappyString(3, 9) == "cab";
    for (int n = 1; n <= 10; n++) {
        vector<string> all; string cur; gen(n, cur, all);
        for (int k = 1; k <= 100; k++) ok &= s.getHappyString(n, k) == (k <= (int)all.size() ? all[k - 1] : "");
    }
    cout << (ok ? "OK 1415" : "FAIL 1415") << endl;
}
