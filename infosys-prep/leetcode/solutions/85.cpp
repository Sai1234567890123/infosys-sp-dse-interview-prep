// LC 85 Maximal Rectangle
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        int R = matrix.size(), C = matrix[0].size(), best = 0;
        vector<int> h(C + 1, 0);              // h[j] = consecutive '1's ending at this row in column j; h[C] = 0 sentinel
        for (int i = 0; i < R; i++) {
            for (int j = 0; j < C; j++) h[j] = matrix[i][j] == '1' ? h[j] + 1 : 0;
            // largest rectangle in histogram h with an increasing stack of indices
            vector<int> st;
            for (int j = 0; j <= C; j++) {
                while (!st.empty() && h[st.back()] >= h[j]) {
                    int height = h[st.back()]; st.pop_back();
                    int left = st.empty() ? -1 : st.back();   // first shorter bar on the left
                    best = max(best, height * (j - left - 1)); // j is the first shorter bar on the right
                }
                st.push_back(j);
            }
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<vector<char>>& m) {
    int R = m.size(), C = m[0].size(), best = 0;
    for (int a = 0; a < R; a++) for (int b = a; b < R; b++) for (int c = 0; c < C; c++) for (int d = c; d < C; d++) {
        bool all = true; for (int i = a; i <= b && all; i++) for (int j = c; j <= d; j++) if (m[i][j] != '1') { all = false; break; }
        if (all) best = max(best, (b - a + 1) * (d - c + 1));
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<vector<char>>> in = {{{'1','0','1','0','0'},{'1','0','1','1','1'},{'1','1','1','1','1'},{'1','0','0','1','0'}},{{'0'}},{{'1'}}};
    vector<int> out = {6,0,1};
    for (int i = 0; i < 3; i++) if (Solution().maximalRectangle(in[i]) != out[i]) { ok = false; cout << "FAIL 85 ex" << i + 1 << "\n"; }
    mt19937 rng(85);
    for (int it = 0; it < 400 && ok; it++) {
        int R = rng() % 6 + 1, C = rng() % 6 + 1; vector<vector<char>> m(R, vector<char>(C));
        for (auto& r : m) for (auto& x : r) x = rng() % 4 ? '1' : '0';
        if (Solution().maximalRectangle(m) != brute(m)) { ok = false; cout << "FAIL 85 brute\n"; }
    }
    if (ok) cout << "OK 85\n";
}
