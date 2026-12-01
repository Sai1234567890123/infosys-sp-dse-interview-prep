// LC 2672 Number of Adjacent Elements With the Same Color
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> colorTheArray(int n, vector<vector<int>>& queries) {
        vector<int> col(n, 0), ans;
        int cnt = 0;
        for (auto& q : queries) {
            int i = q[0], c = q[1];
            // remove pairs that used the old color of i
            if (col[i]) {
                if (i > 0 && col[i - 1] == col[i]) cnt--;
                if (i + 1 < n && col[i + 1] == col[i]) cnt--;
            }
            col[i] = c;
            // add pairs with the new color
            if (i > 0 && col[i - 1] == c) cnt++;
            if (i + 1 < n && col[i + 1] == c) cnt++;
            ans.push_back(cnt);
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> q{{0,2},{1,2},{3,1},{1,1},{2,1}}; ok &= Solution().colorTheArray(4, q) == vector<int>({0,1,1,0,2}); }
    { vector<vector<int>> q{{0,100000}}; ok &= Solution().colorTheArray(1, q) == vector<int>({0}); }
    mt19937 rng(2672);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 6, k = 1 + rng() % 10;
        vector<vector<int>> q(k); for (auto& v : q) v = {(int)(rng() % n), 1 + (int)(rng() % 3)};
        vector<int> col(n, 0), e;
        for (auto& v : q) { col[v[0]] = v[1]; int c = 0; for (int i = 0; i + 1 < n; i++) c += col[i] && col[i] == col[i + 1]; e.push_back(c); }
        if (Solution().colorTheArray(n, q) != e) { ok = false; cout << "FAIL 2672 brute\n"; }
    }
    cout << (ok ? "OK 2672" : "FAIL 2672") << "\n";
}
