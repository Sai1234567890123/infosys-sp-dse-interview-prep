// LC 1562 Find Latest Group of Size M
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findLatestStep(vector<int>& arr, int m) {
        int n = arr.size();
        // len[p] = length of the group of ones that has p as an end point (only ends are kept up to date)
        vector<int> len(n + 2, 0);
        int groupsOfM = 0, ans = -1;
        for (int step = 1; step <= n; step++) {
            int p = arr[step - 1];
            int L = len[p - 1], R = len[p + 1];       // groups touching p on the left / right
            int total = L + R + 1;
            groupsOfM -= (L == m) + (R == m);         // those two groups are merged away
            len[p - L] = len[p + R] = total;          // new group's two ends
            groupsOfM += (total == m);
            if (groupsOfM > 0) ans = step;
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<int> &arr, int m) {
    int n = arr.size(), ans = -1; vector<int> b(n + 2, 0);
    for (int s = 0; s < n; s++) {
        b[arr[s]] = 1; int run = 0; bool has = false;
        for (int i = 1; i <= n + 1; i++) { if (b[i]) run++; else { if (run == m) has = true; run = 0; } }
        if (has) ans = s + 1;
    }
    return ans;
}
int main() {
    bool ok = true;
    { vector<int> a{3,5,1,2,4}; ok &= Solution().findLatestStep(a, 1) == 4; }
    { vector<int> a{3,1,5,4,2}; ok &= Solution().findLatestStep(a, 2) == -1; }
    mt19937 rng(1562);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); iota(a.begin(), a.end(), 1); shuffle(a.begin(), a.end(), rng);
        int m = 1 + rng() % n;
        if (Solution().findLatestStep(a, m) != brute(a, m)) { ok = false; cout << "FAIL 1562 brute\n"; }
    }
    cout << (ok ? "OK 1562" : "FAIL 1562") << "\n";
}
