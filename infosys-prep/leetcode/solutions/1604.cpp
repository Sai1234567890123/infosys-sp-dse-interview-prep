// LC 1604 Alert Using Same Key-Card Three or More Times in a One Hour Period
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> alertNames(vector<string>& keyName, vector<string>& keyTime) {
        unordered_map<string, vector<int>> times;       // name -> minutes since midnight
        for (size_t i = 0; i < keyName.size(); i++) {
            const string &t = keyTime[i];
            times[keyName[i]].push_back(stoi(t.substr(0, 2)) * 60 + stoi(t.substr(3, 2)));
        }
        vector<string> res;
        for (auto &[name, v] : times) {
            sort(v.begin(), v.end());
            for (size_t i = 2; i < v.size(); i++)
                if (v[i] - v[i - 2] <= 60) { res.push_back(name); break; }  // 3 uses within 60 minutes
        }
        sort(res.begin(), res.end());
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<string> n{"daniel","daniel","daniel","luis","luis","luis","luis"}, t{"10:00","10:40","11:00","09:00","11:00","13:00","15:00"};
      ok &= Solution().alertNames(n, t) == vector<string>{"daniel"}; }
    { vector<string> n{"alice","alice","alice","bob","bob","bob","bob"}, t{"12:01","12:00","18:00","21:00","21:20","21:30","23:00"};
      ok &= Solution().alertNames(n, t) == vector<string>{"bob"}; }
    cout << (ok ? "OK 1604" : "FAIL 1604") << endl;
}
