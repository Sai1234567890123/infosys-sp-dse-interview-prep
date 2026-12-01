// LC 3470 Permutations IV
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> permute(int n, long long k) {
        const long long CAP = 2e15;                    // k <= 1e15, so cap counts to avoid overflow
        vector<long long> f(n + 1, 1);                 // capped factorials
        for (int i = 1; i <= n; i++) f[i] = min(CAP, f[i - 1] > CAP / i ? CAP : f[i - 1] * i);
        auto mul = [&](long long a, long long b) { return (a == 0 || b == 0) ? 0 : (a > CAP / b ? CAP : a * b); };
        vector<bool> used(n + 1, false);
        int odd = (n + 1) / 2, even = n / 2;           // unused odd / even numbers
        vector<int> res;
        int last = -1;                                 // parity of previous element
        for (int pos = 0; pos < n; pos++) {
            bool placed = false;
            for (int x = 1; x <= n; x++) {             // smallest candidate first
                if (used[x] || (x % 2) == last) continue;
                int o = odd - (x % 2), e = even - (x % 2 == 0);
                int r = n - pos - 1;                   // remaining slots alternate starting with !parity(x)
                int needOpp = (r + 1) / 2, needSame = r / 2;
                int haveOpp = (x % 2) ? e : o, haveSame = (x % 2) ? o : e;
                long long ways = (haveOpp == needOpp && haveSame == needSame) ? mul(f[o], f[e]) : 0;
                if (k > ways) { k -= ways; continue; } // skip all permutations starting this way
                used[x] = true; res.push_back(x); last = x % 2; odd = o; even = e; placed = true;
                break;
            }
            if (!placed) return {};                    // fewer than k permutations
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    ok &= s.permute(4, 6) == vector<int>({3,4,1,2}); ok &= s.permute(3, 2) == vector<int>({3,2,1}); ok &= s.permute(2, 3).empty();
    for (int n = 1; n <= 8; n++) {
        vector<int> p(n); iota(p.begin(), p.end(), 1); vector<vector<int>> all;
        do { bool g = true; for (int i = 1; i < n; i++) if (p[i] % 2 == p[i - 1] % 2) g = false; if (g) all.push_back(p); } while (next_permutation(p.begin(), p.end()));
        for (long long k = 1; k <= (long long)all.size() + 2; k++) ok &= s.permute(n, k) == (k <= (long long)all.size() ? all[k - 1] : vector<int>());
    }
    ok &= s.permute(100, 1000000000000000LL).size() == 100;
    cout << (ok ? "OK 3470" : "FAIL 3470") << endl;
}
