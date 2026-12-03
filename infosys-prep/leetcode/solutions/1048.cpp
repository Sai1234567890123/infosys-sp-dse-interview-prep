// LC 1048 Longest String Chain
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestStrChain(vector<string>& words) {
        sort(words.begin(), words.end(), [](const string& a, const string& b) { return a.size() < b.size(); });
        unordered_map<string, int> dp;   // dp[w] = longest chain ending at w
        int best = 0;
        for (auto& w : words) {
            int cur = 1;
            for (size_t i = 0; i < w.size(); i++) {
                string pre = w.substr(0, i) + w.substr(i + 1);   // delete one char -> possible predecessor
                auto it = dp.find(pre);
                if (it != dp.end()) cur = max(cur, it->second + 1);
            }
            dp[w] = max(dp[w], cur);
            best = max(best, cur);
        }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<pair<vector<string>, int>> tc = {
        {{"a","b","ba","bca","bda","bdca"},4},
        {{"xbc","pcxbcf","xb","cxbc","pcxbc"},5},
        {{"abcd","dbqca"},1}};
    for (auto& [w, e] : tc) if (Solution().longestStrChain(w) != e) { ok = false; cout << "FAIL 1048\n"; }
    if (ok) cout << "OK 1048\n";
}
