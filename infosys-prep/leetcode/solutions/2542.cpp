// LC 2542 Maximum Subsequence Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxScore(vector<int>& nums1, vector<int>& nums2, int k) {
        int n = nums1.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return nums2[a] > nums2[b]; });
        priority_queue<int, vector<int>, greater<int>> pq;   // k largest nums1 seen so far
        long long sum = 0, best = 0;
        for (int i : idx) {                  // nums2[i] is the minimum of everything taken so far
            pq.push(nums1[i]); sum += nums1[i];
            if ((int)pq.size() > k) { sum -= pq.top(); pq.pop(); }   // drop the smallest nums1
            if ((int)pq.size() == k) best = max(best, sum * nums2[i]);
        }
        return best;
    }
};
// ---- tests ----
long long brute(vector<int>& a, vector<int>& b, int k) {
    int n = a.size(); long long best = 0;
    for (int m = 0; m < (1 << n); m++) if (__builtin_popcount(m) == k) {
        long long s = 0; int mn = INT_MAX;
        for (int i = 0; i < n; i++) if (m >> i & 1) { s += a[i]; mn = min(mn, b[i]); }
        best = max(best, s * mn);
    }
    return best;
}
int main() {
    bool ok = true;
    { Solution s; vector<int> a = {1,3,3,2}, b = {2,1,3,4}; if (s.maxScore(a, b, 3) != 12) { ok = false; cout << "FAIL 2542 ex1\n"; } }
    { Solution s; vector<int> a = {4,2,3,1,1}, b = {7,5,10,9,6}; if (s.maxScore(a, b, 1) != 30) { ok = false; cout << "FAIL 2542 ex2\n"; } }
    mt19937 rng(2542);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 10 + 1, k = rng() % n + 1; vector<int> a(n), b(n);
        for (int i = 0; i < n; i++) { a[i] = rng() % 10; b[i] = rng() % 10; }
        Solution s; if (s.maxScore(a, b, k) != brute(a, b, k)) { ok = false; cout << "FAIL 2542 brute\n"; }
    }
    if (ok) cout << "OK 2542\n";
}
