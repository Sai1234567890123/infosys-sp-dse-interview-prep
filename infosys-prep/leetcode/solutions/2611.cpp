// LC 2611 Mice and Cheese
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int miceAndCheese(vector<int>& reward1, vector<int>& reward2, int k) {
        int n = reward1.size(), total = 0;
        vector<int> gain(n);
        for (int i = 0; i < n; i++) {
            total += reward2[i];                     // start: mouse 2 eats everything
            gain[i] = reward1[i] - reward2[i];       // extra points if mouse 1 takes cheese i instead
        }
        sort(gain.rbegin(), gain.rend());            // best k switches
        for (int i = 0; i < k; i++) total += gain[i];
        return total;
    }
};
// ---- tests ----
int brute(vector<int> a, vector<int> b, int k) {
    int n = a.size(), best = INT_MIN;
    for (int m = 0; m < (1 << n); m++) {
        if (__builtin_popcount(m) != k) continue;
        int s = 0; for (int i = 0; i < n; i++) s += (m >> i & 1) ? a[i] : b[i];
        best = max(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,1,3,4}, b{4,4,1,1}; ok &= Solution().miceAndCheese(a, b, 2) == 15; }
    { vector<int> a{1,1}, b{1,1}; ok &= Solution().miceAndCheese(a, b, 2) == 2; }
    mt19937 rng(67);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n), b(n);
        for (int i = 0; i < n; i++) { a[i] = 1 + rng() % 20; b[i] = 1 + rng() % 20; }
        int k = rng() % (n + 1);
        if (Solution().miceAndCheese(a, b, k) != brute(a, b, k)) ok = false;
    }
    cout << (ok ? "OK 2611" : "FAIL 2611") << "\n";
}
