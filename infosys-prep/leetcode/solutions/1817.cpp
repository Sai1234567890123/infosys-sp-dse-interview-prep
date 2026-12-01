// LC 1817 Finding the Users Active Minutes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findingUsersActiveMinutes(vector<vector<int>>& logs, int k) {
        unordered_map<int, unordered_set<int>> mins;   // user -> distinct minutes
        for (auto& l : logs) mins[l[0]].insert(l[1]);
        vector<int> ans(k, 0);
        for (auto& [user, s] : mins) ans[s.size() - 1]++;   // answer is 1-indexed by UAM
        return ans;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{0,5},{1,2},{0,2},{0,5},{1,3}}, b = {{1,1},{2,2},{2,3}};
    ok &= sol.findingUsersActiveMinutes(a, 5) == vector<int>({0,2,0,0,0});
    ok &= sol.findingUsersActiveMinutes(b, 4) == vector<int>({1,1,0,0});
    puts(ok ? "OK 1817" : "FAIL 1817");
}
