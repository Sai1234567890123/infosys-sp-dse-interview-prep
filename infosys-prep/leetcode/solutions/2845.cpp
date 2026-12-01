// LC 2845 Count of Interesting Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countInterestingSubarrays(vector<int>& nums, int modulo, int k) {
        unordered_map<int, long long> cnt;   // how many prefixes have (count % modulo) == key
        cnt[0] = 1;                          // empty prefix
        long long ans = 0;
        int pre = 0;                         // prefix count of good indices, kept mod modulo
        for (int x : nums) {
            if (x % modulo == k) pre = (pre + 1) % modulo;
            // need earlier prefix p with (pre - p) % modulo == k  ->  p == (pre - k) mod modulo
            int need = ((pre - k) % modulo + modulo) % modulo;
            auto it = cnt.find(need);
            if (it != cnt.end()) ans += it->second;
            cnt[pre]++;
        }
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int>& a, int m, int k) {
    long long r = 0; int n = a.size();
    for (int i = 0; i < n; i++) { int c = 0; for (int j = i; j < n; j++) { c += a[j] % m == k; r += c % m == k; } }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{3,2,4}; if (Solution().countInterestingSubarrays(a, 2, 1) != 3) { ok = false; cout << "FAIL 2845 ex1\n"; } }
    { vector<int> a{3,1,9,6}; if (Solution().countInterestingSubarrays(a, 3, 0) != 2) { ok = false; cout << "FAIL 2845 ex2\n"; } }
    mt19937 rng(17);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 12 + 1, m = rng() % 4 + 1, k = rng() % m; vector<int> a(n); for (auto& x : a) x = rng() % 10 + 1;
        if (Solution().countInterestingSubarrays(a, m, k) != brute(a, m, k)) { ok = false; cout << "FAIL 2845 brute\n"; break; }
    }
    if (ok) cout << "OK 2845\n";
}
