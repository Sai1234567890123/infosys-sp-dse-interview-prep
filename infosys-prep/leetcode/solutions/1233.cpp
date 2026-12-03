// LC 1233 Remove Sub-Folders from the Filesystem
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> removeSubfolders(vector<string>& folder) {
        sort(folder.begin(), folder.end());     // a parent sorts right before all of its sub-folders
        vector<string> res;
        for (const string& f : folder) {
            if (!res.empty()) {
                const string& p = res.back();   // the last kept folder is the only possible parent
                if (f.size() > p.size() && f.compare(0, p.size(), p) == 0 && f[p.size()] == '/')
                    continue;                   // f = p + "/..." -> sub-folder, skip it
            }
            res.push_back(f);
        }
        return res;
    }
};
// ---- tests ----
vector<string> brute(const vector<string>& v) {
    vector<string> r;
    for (auto& f : v) {
        bool sub = false;
        for (auto& p : v) if (p != f && f.size() > p.size() && f.substr(0, p.size()) == p && f[p.size()] == '/') sub = true;
        if (!sub) r.push_back(f);
    }
    sort(r.begin(), r.end()); return r;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<string> v, vector<string> exp) {
        vector<string> got = Solution().removeSubfolders(v);
        sort(got.begin(), got.end()); sort(exp.begin(), exp.end());
        if (got != exp) { ok = false; cout << "FAIL 1233\n"; }
    };
    chk({"/a","/a/b","/c/d","/c/d/e","/c/f"}, {"/a","/c/d","/c/f"});
    chk({"/a","/a/b/c","/a/b/d"}, {"/a"});
    chk({"/a/b/c","/a/b/ca","/a/b/d"}, {"/a/b/c","/a/b/ca","/a/b/d"});
    mt19937 rng(37);
    for (int it = 0; it < 500; it++) {
        set<string> st; int n = 1 + rng() % 8;
        while ((int)st.size() < n) {
            int parts = 1 + rng() % 3; string s;
            for (int p = 0; p < parts; p++) { s += '/'; int len = 1 + rng() % 2; for (int k = 0; k < len; k++) s += char('a' + rng() % 2); }
            st.insert(s);
        }
        vector<string> v(st.begin(), st.end()); shuffle(v.begin(), v.end(), rng);
        chk(v, brute(v));
    }
    cout << (ok ? "OK 1233" : "FAIL 1233") << "\n";
}
