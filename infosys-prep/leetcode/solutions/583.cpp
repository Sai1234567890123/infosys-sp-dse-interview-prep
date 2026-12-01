// LC 583 Delete Operation for Two Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minDistance(string word1, string word2) {
        // keep the longest common subsequence, delete everything else
        int n = word1.size(), m = word2.size();
        vector<vector<int>> lcs(n + 1, vector<int>(m + 1, 0));
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                lcs[i][j] = (word1[i-1] == word2[j-1]) ? lcs[i-1][j-1] + 1
                                                       : max(lcs[i-1][j], lcs[i][j-1]);
        return n + m - 2 * lcs[n][m];
    }
};
// ---- tests ----
int brute(const string& a, const string& b, int i, int j) {
    if (i == (int)a.size()) return b.size() - j;
    if (j == (int)b.size()) return a.size() - i;
    if (a[i] == b[j]) return brute(a, b, i+1, j+1);
    return 1 + min(brute(a, b, i+1, j), brute(a, b, i, j+1));
}
int main() {
    bool ok = true;
    if (Solution().minDistance("sea", "eat") != 2) { ok = false; printf("FAIL 583 ex1\n"); }
    if (Solution().minDistance("leetcode", "etco") != 4) { ok = false; printf("FAIL 583 ex2\n"); }
    mt19937 rng(16);
    for (int it = 0; it < 300; it++) {
        string a(rng()%8+1, 'a'), b(rng()%8+1, 'a'); for (auto& c : a) c = 'a'+rng()%3; for (auto& c : b) c = 'a'+rng()%3;
        if (Solution().minDistance(a, b) != brute(a, b, 0, 0)) { ok = false; printf("FAIL 583 brute\n"); break; }
    }
    if (ok) printf("OK 583\n");
}
