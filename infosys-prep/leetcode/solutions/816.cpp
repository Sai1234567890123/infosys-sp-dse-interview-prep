// LC 816 Ambiguous Coordinates
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // all valid ways to write digit string d as a number (with or without one decimal point)
    vector<string> forms(const string& d) {
        vector<string> res;
        int n = d.size();
        for (int i = 1; i <= n; i++) {           // integer part = d[0..i), fraction = d[i..n)
            string ip = d.substr(0, i), fp = d.substr(i);
            if (ip.size() > 1 && ip[0] == '0') continue;   // no leading zero in integer part
            if (!fp.empty() && fp.back() == '0') continue; // no trailing zero in fraction
            res.push_back(fp.empty() ? ip : ip + "." + fp);
        }
        return res;
    }
public:
    vector<string> ambiguousCoordinates(string s) {
        string d = s.substr(1, s.size() - 2);
        vector<string> ans;
        for (size_t k = 1; k < d.size(); k++)      // split point between x and y
            for (auto& x : forms(d.substr(0, k)))
                for (auto& y : forms(d.substr(k)))
                    ans.push_back("(" + x + ", " + y + ")");
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](string s, vector<string> exp, int id) {
        auto got = Solution().ambiguousCoordinates(s);
        sort(got.begin(), got.end()); sort(exp.begin(), exp.end());
        if (got != exp) { ok = false; cout << "FAIL 816 ex" << id << "\n"; }
    };
    chk("(123)", {"(1, 2.3)","(1, 23)","(1.2, 3)","(12, 3)"}, 1);
    chk("(0123)", {"(0, 1.23)","(0, 12.3)","(0, 123)","(0.1, 2.3)","(0.1, 23)","(0.12, 3)"}, 2);
    chk("(00011)", {"(0, 0.011)","(0.001, 1)"}, 3);
    if (ok) cout << "OK 816\n";
}
