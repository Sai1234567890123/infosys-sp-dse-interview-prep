// LC 823 Binary Trees With Factors
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numFactoredBinaryTrees(vector<int>& arr) {
        const long long MOD = 1e9 + 7;
        sort(arr.begin(), arr.end());               // children are smaller than the parent
        int n = arr.size();
        unordered_map<int, int> pos;                // value -> index
        for (int i = 0; i < n; i++) pos[arr[i]] = i;
        vector<long long> dp(n, 1);                 // dp[i] = trees rooted at arr[i]; 1 = single leaf
        long long total = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (arr[i] % arr[j]) continue;      // left child must divide the root
                auto it = pos.find(arr[i] / arr[j]);
                if (it != pos.end())                // right child = root / left, if present
                    dp[i] = (dp[i] + dp[j] * dp[it->second]) % MOD;
            }
            total = (total + dp[i]) % MOD;
        }
        return (int)total;
    }
};
// ---- tests ----
long long cntTrees(long long v, const set<long long>& s) {   // straight from the definition
    long long c = 1;
    for (long long a : s) if (v % a == 0 && s.count(v / a)) c += cntTrees(a, s) * cntTrees(v / a, s);
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{2,4}; ok &= Solution().numFactoredBinaryTrees(a) == 3; }
    { vector<int> a{2,4,5,10}; ok &= Solution().numFactoredBinaryTrees(a) == 7; }
    mt19937 rng(18);
    for (int it = 0; it < 400 && ok; it++) {
        set<long long> s; int k = 1 + rng() % 8; while ((int)s.size() < k) s.insert(2 + rng() % 40);
        vector<int> a(s.begin(), s.end()); shuffle(a.begin(), a.end(), rng);
        long long exp = 0; for (long long v : s) exp += cntTrees(v, s);
        if (Solution().numFactoredBinaryTrees(a) != exp % 1000000007) ok = false;
    }
    cout << (ok ? "OK 823" : "FAIL 823") << "\n";
}
