// LC 609 Find Duplicate File in System
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<string>> findDuplicate(vector<string>& paths) {
        unordered_map<string, vector<string>> byContent;   // content -> full file paths
        for (auto& p : paths) {
            stringstream ss(p);
            string dir, file;
            ss >> dir;                                     // first token is the directory
            while (ss >> file) {                           // each token: name(content)
                size_t open = file.find('(');
                string name = file.substr(0, open);
                string content = file.substr(open + 1, file.size() - open - 2);
                byContent[content].push_back(dir + "/" + name);
            }
        }
        vector<vector<string>> res;
        for (auto& [content, files] : byContent)
            if (files.size() > 1) res.push_back(files);    // only real duplicates
        return res;
    }
};
// ---- tests ----
vector<vector<string>> norm(vector<vector<string>> v) {    // any order is accepted
    for (auto& g : v) sort(g.begin(), g.end());
    sort(v.begin(), v.end()); return v;
}
int main() {
    bool ok = true;
    { vector<string> p{"root/a 1.txt(abcd) 2.txt(efgh)","root/c 3.txt(abcd)","root/c/d 4.txt(efgh)","root 4.txt(efgh)"};
      vector<vector<string>> e{{"root/a/2.txt","root/c/d/4.txt","root/4.txt"},{"root/a/1.txt","root/c/3.txt"}};
      ok &= norm(Solution().findDuplicate(p)) == norm(e); }
    { vector<string> p{"root/a 1.txt(abcd) 2.txt(efgh)","root/c 3.txt(abcd)","root/c/d 4.txt(efgh)"};
      vector<vector<string>> e{{"root/a/2.txt","root/c/d/4.txt"},{"root/a/1.txt","root/c/3.txt"}};
      ok &= norm(Solution().findDuplicate(p)) == norm(e); }
    { vector<string> p{"root 1.txt(a)","root/b 2.txt(b)"};
      ok &= Solution().findDuplicate(p).empty(); }
    cout << (ok ? "OK 609" : "FAIL 609") << "\n";
}
