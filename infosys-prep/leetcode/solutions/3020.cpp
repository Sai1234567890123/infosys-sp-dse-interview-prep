// LC 3020 Find the Maximum Number of Elements in Subset
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumLength(vector<int>& nums) {
        unordered_map<long long, int> cnt;
        for (int x : nums) cnt[x]++;
        int best = 0;
        if (cnt.count(1)) best = cnt[1] % 2 ? cnt[1] : cnt[1] - 1;   // 1,1,...,1 needs odd length
        for (auto& [base, c] : cnt) {
            if (base == 1) continue;
            long long x = base;
            int len = 0;
            while (cnt.count(x) && cnt[x] >= 2) {   // x appears on both sides of the peak
                len += 2;
                x = x * x;                          // next value: squared
                if (x > 1000000000LL) break;        // larger than any value
            }
            if (x <= 1000000000LL && cnt.count(x)) len += 1;   // x itself is the peak
            else len -= 1;                                     // reuse the last pair as the peak
            best = max(best, len);
        }
        return best;
    }
};
// ---- tests ----
bool isPattern(vector<long long> s) {                  // multiset s can form [x, x^2, ..., x^k, ..., x^2, x]?
    if (s.size() % 2 == 0) return false;
    sort(s.begin(), s.end());
    int m = s.size() / 2; vector<long long> need; long long v = s[0];
    for (int i = 0; i < m; i++) { need.push_back(v); need.push_back(v); if (v > 2000000) return false; v = v * v; }
    need.push_back(v); sort(need.begin(), need.end());
    return need == s;
}
int brute(const vector<int>& a) {
    int n = a.size(), best = 0;
    for (int msk = 1; msk < (1 << n); msk++) {
        vector<long long> s; for (int i = 0; i < n; i++) if (msk >> i & 1) s.push_back(a[i]);
        if ((int)s.size() > best && isPattern(s)) best = s.size();
    }
    return best;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {5,4,1,2,2}, b = {1,3,2,4};
    ok &= sol.maximumLength(a) == 3;
    ok &= sol.maximumLength(b) == 1;
    mt19937 rng(103);
    const int pool[] = {1, 2, 3, 4, 9, 16, 81, 256};
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 2; vector<int> v(n); for (int& x : v) x = pool[rng() % 8];
        if (sol.maximumLength(v) != brute(v)) { ok = false; }
    }
    vector<int> big = {1000000000, 1000000000, 31622, 31622};
    ok &= sol.maximumLength(big) == 1;
    puts(ok ? "OK 3020" : "FAIL 3020");
}
