// LC 811 Subdomain Visit Count
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> subdomainVisits(vector<string>& cpdomains) {
        unordered_map<string, int> visits;
        for (auto& cp : cpdomains) {
            size_t sp = cp.find(' ');
            int rep = stoi(cp.substr(0, sp));
            string dom = cp.substr(sp + 1);
            visits[dom] += rep;                          // the full domain
            for (size_t i = 0; i < dom.size(); i++)
                if (dom[i] == '.') visits[dom.substr(i + 1)] += rep;   // every parent domain
        }
        vector<string> res;
        for (auto& [d, c] : visits) res.push_back(to_string(c) + " " + d);
        return res;
    }
};
// ---- tests ----
vector<string> srt(vector<string> v) { sort(v.begin(), v.end()); return v; }
int main() {
    bool ok = true;
    { vector<string> c{"9001 discuss.leetcode.com"};
      ok &= srt(Solution().subdomainVisits(c)) == srt({"9001 leetcode.com","9001 discuss.leetcode.com","9001 com"}); }
    { vector<string> c{"900 google.mail.com", "50 yahoo.com", "1 intel.mail.com", "5 wiki.org"};
      ok &= srt(Solution().subdomainVisits(c)) == srt({"901 mail.com","50 yahoo.com","900 google.mail.com","5 wiki.org","5 org","1 intel.mail.com","951 com"}); }
    cout << (ok ? "OK 811" : "FAIL 811") << "\n";
}
