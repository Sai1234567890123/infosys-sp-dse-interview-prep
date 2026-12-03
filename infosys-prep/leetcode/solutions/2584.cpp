// LC 2584 Split the Array to Make Coprime Products
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findValidSplit(vector<int>& nums) {
        int n = nums.size(), mx = *max_element(nums.begin(), nums.end());
        vector<int> spf(mx + 1, 0);                  // smallest prime factor sieve
        for (int i = 2; i <= mx; i++) if (!spf[i])
            for (int j = i; j <= mx; j += i) if (!spf[j]) spf[j] = i;
        auto primes = [&](int x) { vector<int> p; while (x > 1) { int q = spf[x]; p.push_back(q); while (x % q == 0) x /= q; } return p; };
        unordered_map<int, int> last;                // prime -> last index where it appears
        for (int i = 0; i < n; i++) for (int p : primes(nums[i])) last[p] = i;
        int reach = 0;                               // left part must extend at least to here
        for (int i = 0; i < n - 1; i++) {
            for (int p : primes(nums[i])) reach = max(reach, last[p]);
            if (reach == i) return i;                // no prime of the prefix appears later
        }
        return -1;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size();
    for (int i = 0; i + 1 < n; i++) {
        bool okSplit = true;
        for (int x = 0; x <= i && okSplit; x++) for (int y = i + 1; y < n; y++) if (gcd(a[x], a[y]) > 1) { okSplit = false; break; }
        if (okSplit) return i;
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<int> a{4,7,8,15,3,5}; ok &= Solution().findValidSplit(a) == 2; }
    { vector<int> a{4,7,15,8,3,5}; ok &= Solution().findValidSplit(a) == -1; }
    if (!ok) { cout << "FAIL 2584 examples\n"; return 0; }
    mt19937 rng(29);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 40;
        if (Solution().findValidSplit(a) != brute(a)) { cout << "FAIL 2584 brute\n"; return 0; }
    }
    cout << "OK 2584\n";
}
