// LC 2933 High-Access Employees
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> findHighAccessEmployees(vector<vector<string>>& access_times) {
        unordered_map<string, vector<int>> t;           // name -> minutes since midnight
        for (auto &a : access_times)
            t[a[0]].push_back(stoi(a[1].substr(0, 2)) * 60 + stoi(a[1].substr(2, 2)));
        vector<string> res;
        for (auto &[name, v] : t) {
            sort(v.begin(), v.end());
            for (size_t i = 2; i < v.size(); i++)
                if (v[i] - v[i - 2] < 60) { res.push_back(name); break; }  // strictly less than one hour
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto run = [](vector<vector<string>> a) { auto r = Solution().findHighAccessEmployees(a); sort(r.begin(), r.end()); return r; };
    ok &= run({{"a","0549"},{"b","0457"},{"a","0532"},{"a","0621"},{"b","0540"}}) == vector<string>{"a"};
    ok &= run({{"d","0002"},{"c","0808"},{"c","0829"},{"e","0215"},{"d","1508"},{"d","1444"},{"d","1410"},{"c","0809"}}) == vector<string>{"c","d"};
    ok &= run({{"cd","1025"},{"ab","1025"},{"cd","1046"},{"cd","1055"},{"ab","1124"},{"ab","1120"}}) == vector<string>{"ab","cd"};
    cout << (ok ? "OK 2933" : "FAIL 2933") << endl;
}
