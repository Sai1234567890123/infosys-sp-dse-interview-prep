// LC 2100 Find Good Days to Rob the Bank
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> goodDaysToRobBank(vector<int>& security, int time) {
        int n = security.size();
        vector<int> dec(n, 0), inc(n, 0);
        // dec[i] = how many days before i form a non-increasing run ending at i
        for (int i = 1; i < n; i++) if (security[i] <= security[i - 1]) dec[i] = dec[i - 1] + 1;
        // inc[i] = how many days after i form a non-decreasing run starting at i
        for (int i = n - 2; i >= 0; i--) if (security[i] <= security[i + 1]) inc[i] = inc[i + 1] + 1;
        vector<int> res;
        for (int i = 0; i < n; i++) if (dec[i] >= time && inc[i] >= time) res.push_back(i);
        return res;
    }
};
// ---- tests ----
vector<int> brute(vector<int> a, int T) { int n = a.size(); vector<int> r;
    for (int i = T; i + T < n; i++) { bool g = true; for (int j = i - T; j < i; j++) if (a[j] < a[j+1]) g = false; for (int j = i; j < i + T; j++) if (a[j] > a[j+1]) g = false; if (g) r.push_back(i); }
    return r; }
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int T, vector<int> exp) { if (Solution().goodDaysToRobBank(a, T) != exp) { ok = false; puts("FAIL 2100"); } };
    chk({5,3,3,3,5,6,2}, 2, {2,3}); chk({1,1,1,1,1}, 0, {0,1,2,3,4}); chk({1,2,3,4,5,6}, 2, {});
    mt19937 rng(14);
    for (int t = 0; t < 400; t++) { int n = rng() % 10 + 1, T = rng() % 4; vector<int> a(n); for (auto& v : a) v = rng() % 4; chk(a, T, brute(a, T)); }
    if (ok) puts("OK 2100");
}
