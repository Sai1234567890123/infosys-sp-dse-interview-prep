// LC 1282 Group the People Given the Group Size They Belong To
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> groupThePeople(vector<int>& groupSizes) {
        vector<vector<int>> res;
        unordered_map<int, vector<int>> open;   // size -> group currently being filled
        for (int i = 0; i < (int)groupSizes.size(); i++) {
            int g = groupSizes[i];
            open[g].push_back(i);
            if ((int)open[g].size() == g) {      // group full: emit it and start a new one
                res.push_back(open[g]);
                open[g].clear();
            }
        }
        return res;
    }
};
// ---- tests ----
bool valid(vector<int> gs, vector<vector<int>> r) {
    vector<int> seen(gs.size(), 0);
    for (auto& g : r) for (int p : g) { if (p < 0 || p >= (int)gs.size() || seen[p]++ || gs[p] != (int)g.size()) return false; }
    for (int x : seen) if (x != 1) return false;
    return true;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> gs) { if (!valid(gs, Solution().groupThePeople(gs))) { ok = false; puts("FAIL 1282"); } };
    chk({3,3,3,3,3,1,3}); chk({2,1,3,3,3,2});
    mt19937 rng(19);
    for (int t = 0; t < 300; t++) {   // random valid inputs
        vector<int> gs; int groups = rng() % 5 + 1;
        for (int k = 0; k < groups; k++) { int s = rng() % 4 + 1; for (int j = 0; j < s; j++) gs.push_back(s); }
        shuffle(gs.begin(), gs.end(), rng); chk(gs);
    }
    if (ok) puts("OK 1282");
}
