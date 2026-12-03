// LC 2761 Prime Pairs With Target Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> findPrimePairs(int n) {
        vector<bool> comp(n + 1, false);               // sieve of Eratosthenes up to n
        if (n >= 0) comp[0] = true;
        if (n >= 1) comp[1] = true;
        for (long long i = 2; i * i <= n; i++)
            if (!comp[i]) for (long long j = i * i; j <= n; j += i) comp[j] = true;
        vector<vector<int>> res;
        for (int x = 2; x <= n - x; x++)               // x <= y keeps pairs unique and sorted
            if (!comp[x] && !comp[n - x]) res.push_back({x, n - x});
        return res;
    }
};
// ---- tests ----
bool isP(int x) { if (x < 2) return false; for (int d = 2; d * d <= x; d++) if (x % d == 0) return false; return true; }
vector<vector<int>> brute(int n) {
    vector<vector<int>> r;
    for (int x = 1; x <= n; x++) for (int y = x; y <= n; y++) if (x + y == n && isP(x) && isP(y)) r.push_back({x, y});
    return r;
}
int main() {
    bool ok = true;
    ok &= Solution().findPrimePairs(10) == vector<vector<int>>{{3,7},{5,5}};
    ok &= Solution().findPrimePairs(2).empty();
    for (int n = 1; n <= 400 && ok; n++) ok &= Solution().findPrimePairs(n) == brute(n);
    ok &= Solution().findPrimePairs(1000000).size() == 5402;   // Goldbach partitions of 1e6
    cout << (ok ? "OK 2761" : "FAIL 2761") << "\n";
}
