// LC 93 Restore IP Addresses
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<string> res;
    void go(const string& s, int i, int parts, string cur) {
        int left = s.size() - i;
        if (parts == 4) { if (left == 0) res.push_back(cur.substr(1)); return; }
        if (left < 4 - parts || left > 3 * (4 - parts)) return;   // prune impossible lengths
        int val = 0;
        for (int len = 1; len <= 3 && i + len <= (int)s.size(); len++) {
            if (len > 1 && s[i] == '0') break;                     // no leading zeros
            val = val * 10 + (s[i + len - 1] - '0');
            if (val > 255) break;
            go(s, i + len, parts + 1, cur + "." + s.substr(i, len));
        }
    }
public:
    vector<string> restoreIpAddresses(string s) {
        res.clear();
        go(s, 0, 0, "");
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](string s, vector<string> e) { Solution so; auto r = so.restoreIpAddresses(s); sort(r.begin(), r.end()); sort(e.begin(), e.end()); return r == e; };
    ok &= chk("25525511135", {"255.255.11.135","255.255.111.35"});
    ok &= chk("0000", {"0.0.0.0"});
    ok &= chk("101023", {"1.0.10.23","1.0.102.3","10.1.0.23","10.10.2.3","101.0.2.3"});
    ok &= chk("1", {});
    cout << (ok ? "OK 93" : "FAIL 93") << endl;
}
