// LC 1366 Rank Teams by Votes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string rankTeams(vector<string>& votes) {
        int m = votes[0].size();
        vector<vector<int>> cnt(26, vector<int>(m, 0));   // cnt[team][position]
        for (auto &v : votes)
            for (int p = 0; p < m; p++) cnt[v[p] - 'A'][p]++;
        string res = votes[0];
        sort(res.begin(), res.end(), [&](char a, char b) {
            if (cnt[a - 'A'] != cnt[b - 'A']) return cnt[a - 'A'] > cnt[b - 'A'];  // lexicographic compare of count rows
            return a < b;                                                         // full tie: alphabetical
        });
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<string> v{"ABC","ACB","ABC","ACB","ACB"}; ok &= Solution().rankTeams(v) == "ACB"; }
    { vector<string> v{"WXYZ","XYZW"}; ok &= Solution().rankTeams(v) == "XWYZ"; }
    { vector<string> v{"ZMNAGUEDSJYLBOPHRQICWFXTVK"}; ok &= Solution().rankTeams(v) == "ZMNAGUEDSJYLBOPHRQICWFXTVK"; }
    cout << (ok ? "OK 1366" : "FAIL 1366") << endl;
}
