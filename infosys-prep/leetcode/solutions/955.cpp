// LC 955 Delete Columns to Make Sorted II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minDeletionSize(vector<string>& strs) {
        int n = strs.size(), w = strs[0].size(), del = 0;
        vector<bool> done(n - 1, false);   // done[i]: strs[i] < strs[i+1] already decided by kept columns
        for (int c = 0; c < w; c++) {
            bool bad = false;
            for (int i = 0; i + 1 < n; i++)
                if (!done[i] && strs[i][c] > strs[i + 1][c]) { bad = true; break; }
            if (bad) { del++; continue; }     // keeping this column would break the order: delete it
            for (int i = 0; i + 1 < n; i++)   // keep it and record the pairs it now separates
                if (strs[i][c] < strs[i + 1][c]) done[i] = true;
        }
        return del;
    }
};
// ---- tests ----
int brute(const vector<string>& s) {
    int n = s.size(), w = s[0].size(), best = w;
    for (int m = 0; m < (1 << w); m++) {            // m = set of kept columns
        vector<string> t(n);
        for (int i = 0; i < n; i++) for (int c = 0; c < w; c++) if (m >> c & 1) t[i] += s[i][c];
        if (is_sorted(t.begin(), t.end())) best = min(best, w - __builtin_popcount(m));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<string> s{"ca","bb","ac"}; ok &= Solution().minDeletionSize(s) == 1; }
    { vector<string> s{"xc","yb","za"}; ok &= Solution().minDeletionSize(s) == 0; }
    { vector<string> s{"zyx","wvu","tsr"}; ok &= Solution().minDeletionSize(s) == 3; }
    mt19937 rng(6);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 5, w = 1 + rng() % 6; vector<string> s(n, string(w, 'a'));
        for (auto& x : s) for (auto& ch : x) ch = 'a' + rng() % 3;
        if (Solution().minDeletionSize(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 955" : "FAIL 955") << "\n";
}
