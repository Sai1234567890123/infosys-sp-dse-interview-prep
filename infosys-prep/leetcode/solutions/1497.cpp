// LC 1497 Check If Array Pairs Are Divisible by k
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canArrange(vector<int>& arr, int k) {
        vector<int> cnt(k, 0);
        for (int x : arr) cnt[((x % k) + k) % k]++;   // normalise negative remainders
        if (cnt[0] % 2) return false;                 // remainder 0 pairs with itself
        for (int r = 1; r < k; r++) {
            if (2 * r == k) { if (cnt[r] % 2) return false; }   // k/2 pairs with itself
            else if (cnt[r] != cnt[k - r]) return false;        // r must pair with k-r
        }
        return true;
    }
};
// ---- tests ----
bool brute(vector<int> a, int k) {
    if (a.empty()) return true;
    for (size_t j = 1; j < a.size(); j++) if (((long long)a[0] + a[j]) % k == 0) {
        vector<int> b; for (size_t i = 1; i < a.size(); i++) if (i != j) b.push_back(a[i]);
        if (brute(b, k)) return true;
    }
    return false;
}
int main() {
    bool ok = true; Solution s;
    { vector<int> a{1,2,3,4,5,10,6,7,8,9}; if (s.canArrange(a, 5) != true) ok = false; }
    { vector<int> a{1,2,3,4,5,6}; if (s.canArrange(a, 7) != true) ok = false; }
    { vector<int> a{1,2,3,4,5,6}; if (s.canArrange(a, 10) != false) ok = false; }
    mt19937 rng(14);
    for (int t = 0; t < 600 && ok; t++) {
        int n = 2 * (rng() % 4 + 1), k = rng() % 6 + 1; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 21) - 10;
        if (s.canArrange(a, k) != brute(a, k)) ok = false;
    }
    puts(ok ? "OK 1497" : "FAIL 1497");
}
