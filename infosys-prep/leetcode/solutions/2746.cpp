// LC 2746 Decremental String Concatenation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimizeConcatenatedLength(vector<string>& words) {
        const int INF = 1e9;
        // only the first and last letter of the built string matter for future joins
        vector<vector<int>> dp(26, vector<int>(26, INF));   // dp[first][last] = min length
        dp[words[0].front() - 'a'][words[0].back() - 'a'] = words[0].size();
        for (size_t i = 1; i < words.size(); i++) {
            int f = words[i].front() - 'a', l = words[i].back() - 'a', len = words[i].size();
            vector<vector<int>> nd(26, vector<int>(26, INF));
            for (int a = 0; a < 26; a++) for (int b = 0; b < 26; b++) {
                if (dp[a][b] == INF) continue;
                nd[a][l] = min(nd[a][l], dp[a][b] + len - (b == f));   // str + word
                nd[f][b] = min(nd[f][b], dp[a][b] + len - (l == a));   // word + str
            }
            dp = move(nd);
        }
        int ans = INF;
        for (auto& row : dp) for (int v : row) ans = min(ans, v);
        return ans;
    }
};
// ---- tests ----
string join(const string& x, const string& y) { return x.back() == y.front() ? x + y.substr(1) : x + y; }
int brute(const vector<string>& w) {
    int n = w.size(), best = INT_MAX;
    for (int mask = 0; mask < (1 << (n - 1)); mask++) {
        string s = w[0];
        for (int i = 1; i < n; i++) s = (mask >> (i - 1) & 1) ? join(w[i], s) : join(s, w[i]);
        best = min(best, (int)s.size());
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<string> w{"aa","ab","bc"}; ok &= Solution().minimizeConcatenatedLength(w) == 4; }
    { vector<string> w{"ab","b"}; ok &= Solution().minimizeConcatenatedLength(w) == 2; }
    { vector<string> w{"aaa","c","aba"}; ok &= Solution().minimizeConcatenatedLength(w) == 6; }
    if (!ok) { cout << "FAIL 2746 examples\n"; return 0; }
    mt19937 rng(103);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 9; vector<string> w(n);
        for (auto& s : w) { int L = 1 + rng() % 3; s = string(L, 'a'); for (auto& c : s) c = 'a' + rng() % 3; }
        if (Solution().minimizeConcatenatedLength(w) != brute(w)) { cout << "FAIL 2746 brute\n"; return 0; }
    }
    cout << "OK 2746\n";
}
