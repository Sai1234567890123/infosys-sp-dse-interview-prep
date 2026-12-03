// LC 2171 Removing Minimum Number of Magic Beans
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumRemoval(vector<int>& beans) {
        sort(beans.begin(), beans.end());
        long long n = beans.size(), total = 0;
        for (int b : beans) total += b;
        long long best = LLONG_MAX;
        for (int i = 0; i < n; i++) {
            // final level = beans[i]: bags before i are emptied, bags i..n-1 keep beans[i] each
            long long kept = (long long)beans[i] * (n - i);
            best = min(best, total - kept);
        }
        return best;
    }
};
// ---- tests ----
long long brute(vector<int> b) {
    long long best = LLONG_MAX; int mx = *max_element(b.begin(), b.end());
    for (int t = 0; t <= mx; t++) {   // try every final level t (0 = empty everything)
        long long r = 0;
        for (int x : b) r += (x < t) ? x : x - t;
        best = min(best, r);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> b{4,1,6,5}; ok &= Solution().minimumRemoval(b) == 4; }
    { vector<int> b{2,10,3,2}; ok &= Solution().minimumRemoval(b) == 7; }
    mt19937 rng(2171);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8; vector<int> b(n);
        for (auto &x : b) x = 1 + rng() % 15;
        vector<int> c = b;
        if (Solution().minimumRemoval(c) != brute(b)) { ok = false; cout << "FAIL 2171 brute\n"; }
    }
    cout << (ok ? "OK 2171" : "FAIL 2171") << "\n";
}
