// LC 3301 Maximize the Total Height of Unique Towers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumTotalSum(vector<int>& maximumHeight) {
        vector<int> h = maximumHeight;
        sort(h.rbegin(), h.rend());                  // tallest limit first
        long long sum = 0, prev = LLONG_MAX;         // height given to the previous tower
        for (int x : h) {
            long long cur = min<long long>(x, prev - 1);   // as tall as allowed, below the previous one
            if (cur <= 0) return -1;                 // ran out of positive distinct heights
            sum += cur;
            prev = cur;
        }
        return sum;
    }
};
// ---- tests ----
long long brute(vector<int> m) {
    int n = m.size(); long long best = -1; vector<int> h(n);
    function<void(int)> rec = [&](int i) {
        if (i == n) { set<int> s(h.begin(), h.end()); if ((int)s.size() == n) best = max(best, accumulate(h.begin(), h.end(), 0LL)); return; }
        for (int v = 1; v <= m[i]; v++) { h[i] = v; rec(i + 1); }
    };
    rec(0); return best;
}
int main() {
    bool ok = true;
    { vector<int> a{2,3,4,3}; ok &= Solution().maximumTotalSum(a) == 10; }
    { vector<int> a{15,10}; ok &= Solution().maximumTotalSum(a) == 25; }
    { vector<int> a{2,2,1}; ok &= Solution().maximumTotalSum(a) == -1; }
    mt19937 rng(109);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 5; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 6;
        if (Solution().maximumTotalSum(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 3301" : "FAIL 3301") << "\n";
}
