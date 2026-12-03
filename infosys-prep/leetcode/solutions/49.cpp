// LC 49 Group Anagrams
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;   // sorted letters -> words
        for (auto &s : strs) {
            string key = s;
            sort(key.begin(), key.end());               // anagrams share the same sorted form
            groups[key].push_back(s);
        }
        vector<vector<string>> res;
        for (auto &[k, g] : groups) res.push_back(g);
        return res;
    }
};
// ---- tests ----
// any order is accepted: normalise before comparing
vector<vector<string>> norm(vector<vector<string>> g) { for (auto &x : g) sort(x.begin(), x.end()); sort(g.begin(), g.end()); return g; }
int main() {
    bool ok = true;
    { vector<string> s{"eat","tea","tan","ate","nat","bat"};
      ok &= norm(Solution().groupAnagrams(s)) == norm({{"bat"},{"nat","tan"},{"ate","eat","tea"}}); }
    { vector<string> s{""}; ok &= norm(Solution().groupAnagrams(s)) == norm({{""}}); }
    { vector<string> s{"a"}; ok &= norm(Solution().groupAnagrams(s)) == norm({{"a"}}); }
    cout << (ok ? "OK 49" : "FAIL 49") << endl;
}
