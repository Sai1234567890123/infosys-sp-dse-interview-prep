// LC 1442 Count Triplets That Can Form Two Arrays of Equal XOR
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countTriplets(vector<int>& arr) {
        // a == b  <=>  arr[i]^...^arr[k] == 0  <=>  pre[i] == pre[k+1]
        // every such (i, k) gives k - i valid choices of j.
        unordered_map<int, long long> cnt, sumIdx;   // prefix value -> how many times seen, sum of their indices
        int pre = 0;
        long long ans = 0;
        cnt[0] = 1; sumIdx[0] = 0;                   // pre[0] = 0 at index 0
        for (int k = 0; k < (int)arr.size(); k++) {
            pre ^= arr[k];                           // pre = pre[k+1]
            // sum over earlier i with pre[i]==pre of (k - i) = cnt*k - sum(i)
            ans += cnt[pre] * k - sumIdx[pre];
            cnt[pre] += 1;
            sumIdx[pre] += k + 1;                    // this prefix sits at index k+1
        }
        return (int)ans;
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(), c = 0;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j; k < n; k++) {
        int x = 0, y = 0;
        for (int t = i; t < j; t++) x ^= a[t];
        for (int t = j; t <= k; t++) y ^= a[t];
        if (x == y) c++;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{2,3,1,6,7}; int r = Solution().countTriplets(a); if (r != 4) { ok = false; cout << "ex1 got " << r << "\n"; } }
    { vector<int> a{1,1,1,1,1}; int r = Solution().countTriplets(a); if (r != 10) { ok = false; cout << "ex2 got " << r << "\n"; } }
    mt19937 rng(7);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 7;
        if (Solution().countTriplets(a) != brute(a)) { ok = false; cout << "brute mismatch\n"; }
    }
    cout << (ok ? "OK 1442" : "FAIL 1442") << "\n";
}
