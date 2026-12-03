// LC 3524 Find X Value of Array I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> resultArray(vector<int>& nums, int k) {
        // Removing a prefix and a suffix leaves exactly one non-empty subarray.
        vector<long long> result(k, 0), cnt(k, 0);   // cnt[r] = subarrays ending at i with product % k == r
        for (int x : nums) {
            int a = x % k;
            vector<long long> nxt(k, 0);
            for (int r = 0; r < k; r++) nxt[r * a % k] += cnt[r];   // extend each earlier subarray by x
            nxt[a]++;                                               // the subarray [x] alone
            cnt = nxt;
            for (int r = 0; r < k; r++) result[r] += cnt[r];
        }
        return result;
    }
};
// ---- tests ----
vector<long long> brute(const vector<int>& a, int k) {
    vector<long long> r(k, 0); int n = a.size();
    for (int i = 0; i < n; i++) { long long p = 1; for (int j = i; j < n; j++) { p = p * (a[j] % k) % k; r[p]++; } }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4,5}; ok &= Solution().resultArray(a, 3) == vector<long long>{9,2,4}; }
    { vector<int> a{1,2,4,8,16,32}; ok &= Solution().resultArray(a, 4) == vector<long long>{18,1,2,0}; }
    { vector<int> a{1,1,2,1,1}; ok &= Solution().resultArray(a, 2) == vector<long long>{9,6}; }
    mt19937 rng(163);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12, k = 1 + rng() % 5; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 1000000000;
        if (Solution().resultArray(a, k) != brute(a, k)) ok = false;
    }
    cout << (ok ? "OK 3524" : "FAIL 3524") << "\n";
}
