// LC 2305 Fair Distribution of Cookies
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int best;
    void go(vector<int>& c, int i, vector<int>& kids, int curMax) {
        if (curMax >= best) return;                    // cannot beat current answer
        if (i == (int)c.size()) { best = curMax; return; }
        for (int j = 0; j < (int)kids.size(); j++) {
            kids[j] += c[i];
            go(c, i + 1, kids, max(curMax, kids[j]));
            kids[j] -= c[i];
            if (kids[j] == 0) break;                   // empty kids are interchangeable: try only one
        }
    }
public:
    int distributeCookies(vector<int>& cookies, int k) {
        sort(cookies.rbegin(), cookies.rend());        // big bags first prunes faster
        vector<int> kids(k, 0);
        best = INT_MAX;
        go(cookies, 0, kids, 0);
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& c, int k) {
    int n = c.size(), total = 1, best = INT_MAX; for (int i = 0; i < n; i++) total *= k;
    for (int code = 0; code < total; code++) { vector<int> s(k, 0); int x = code; for (int i = 0; i < n; i++) { s[x % k] += c[i]; x /= k; }
        best = min(best, *max_element(s.begin(), s.end())); }
    return best;
}
int main() {
    bool ok = true; Solution s;
    vector<int> a = {8,15,10,20,8}, b = {6,1,3,2,2,4,1,2};
    ok &= s.distributeCookies(a, 2) == 31; ok &= s.distributeCookies(b, 3) == 7;
    mt19937 rng(23);
    for (int it = 0; it < 300; it++) {
        int n = rng() % 6 + 2, k = rng() % (n - 1) + 2; vector<int> c(n); for (auto& x : c) x = rng() % 20 + 1;
        vector<int> c2 = c;
        if (s.distributeCookies(c2, k) != brute(c, k)) ok = false;
    }
    cout << (ok ? "OK 2305" : "FAIL 2305") << endl;
}
