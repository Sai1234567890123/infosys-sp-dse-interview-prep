// LC 2545 Sort the Students by Their Kth Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> sortTheStudents(vector<vector<int>>& score, int k) {
        // each row is one student; order rows by column k, highest first
        sort(score.begin(), score.end(), [k](const vector<int>& a, const vector<int>& b) {
            return a[k] > b[k];
        });
        return score;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<vector<int>> s, int k) {   // selection sort on rows
    for (size_t i = 0; i < s.size(); i++) { size_t b = i; for (size_t j = i + 1; j < s.size(); j++) if (s[j][k] > s[b][k]) b = j; swap(s[i], s[b]); }
    return s;
}
int main() {
    bool ok = true;
    { vector<vector<int>> s{{10,6,9,1},{7,5,11,2},{4,8,3,15}}; ok &= Solution().sortTheStudents(s, 2) == vector<vector<int>>{{7,5,11,2},{10,6,9,1},{4,8,3,15}}; }
    { vector<vector<int>> s{{3,4},{5,6}}; ok &= Solution().sortTheStudents(s, 0) == vector<vector<int>>{{5,6},{3,4}}; }
    mt19937 rng(25);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 4, k = rng() % n;
        vector<int> pool(m * n); iota(pool.begin(), pool.end(), 1); shuffle(pool.begin(), pool.end(), rng);   // distinct scores
        vector<vector<int>> s(m, vector<int>(n)); for (int i = 0; i < m * n; i++) s[i / n][i % n] = pool[i];
        auto c = s;
        if (Solution().sortTheStudents(c, k) != brute(s, k)) ok = false;
    }
    cout << (ok ? "OK 2545" : "FAIL 2545") << "\n";
}
