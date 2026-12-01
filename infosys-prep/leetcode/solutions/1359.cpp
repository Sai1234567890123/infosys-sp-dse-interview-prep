// LC 1359 Count All Valid Pickup and Delivery Options
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countOrders(int n) {
        const long long MOD = 1e9 + 7;
        long long ans = 1;
        // adding order i to a valid sequence of length 2(i-1):
        // there are 2i-1 gaps; choosing 2 positions with P before D gives (2i-1)*2i/2 = i*(2i-1)
        for (long long i = 2; i <= n; i++)
            ans = ans * (i * (2 * i - 1) % MOD) % MOD;
        return (int)ans;
    }
};
// ---- tests ----
int brute(int n) {   // permute 2n events and check P_i before D_i
    vector<int> v; for (int i = 0; i < 2 * n; i++) v.push_back(i);
    int cnt = 0;
    do {
        vector<int> pos(2 * n); for (int i = 0; i < 2 * n; i++) pos[v[i]] = i;
        bool good = true; for (int i = 0; i < n; i++) if (pos[2 * i] > pos[2 * i + 1]) good = false;
        cnt += good;
    } while (next_permutation(v.begin(), v.end()));
    return cnt;
}
int main() {
    bool ok = true;
    vector<pair<int,int>> tc = {{1,1},{2,6},{3,90}};
    for (auto [n, e] : tc) if (Solution().countOrders(n) != e) { ok = false; cout << "FAIL 1359 n=" << n << "\n"; }
    for (int n = 1; n <= 4; n++) if (Solution().countOrders(n) != brute(n)) { ok = false; cout << "FAIL 1359 brute\n"; }
    if (ok) cout << "OK 1359\n";
}
