// LC 3044 Most Frequent Prime
#include <bits/stdc++.h>
using namespace std;
class Solution {
    bool isPrime(int x) {
        if (x < 2) return false;
        for (int d = 2; (long long)d * d <= x; d++) if (x % d == 0) return false;
        return true;
    }
public:
    int mostFrequentPrime(vector<vector<int>>& mat) {
        int m = mat.size(), n = mat[0].size();
        unordered_map<int, int> freq;                  // prime > 10 -> how many times it was formed
        int dr[8] = {0, 1, 1, 1, 0, -1, -1, -1}, dc[8] = {1, 1, 0, -1, -1, -1, 0, 1};
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++)
            for (int d = 0; d < 8; d++) {
                int r = i, c = j, num = 0;
                while (r >= 0 && c >= 0 && r < m && c < n) {   // walk straight, appending digits
                    num = num * 10 + mat[r][c];
                    if (num > 10 && isPrime(num)) freq[num]++;
                    r += dr[d]; c += dc[d];
                }
            }
        int best = -1, bestF = 0;
        for (auto& [p, f] : freq)                      // highest frequency, ties -> larger prime
            if (f > bestF || (f == bestF && p > best)) { best = p; bestF = f; }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,1},{9,9},{1,1}}; ok &= Solution().mostFrequentPrime(g) == 19; }
    { vector<vector<int>> g{{7}}; ok &= Solution().mostFrequentPrime(g) == -1; }
    { vector<vector<int>> g{{9,7,8},{4,6,5},{2,8,6}}; ok &= Solution().mostFrequentPrime(g) == 97; }
    cout << (ok ? "OK 3044" : "FAIL 3044") << "\n";
}
