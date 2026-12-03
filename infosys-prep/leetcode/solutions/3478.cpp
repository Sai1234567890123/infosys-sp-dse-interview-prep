// LC 3478 Choose K Elements With Maximum Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> findMaxSum(vector<int>& nums1, vector<int>& nums2, int k) {
        int n = nums1.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return nums1[a] < nums1[b]; });
        priority_queue<int, vector<int>, greater<int>> heap;   // the k largest nums2 seen so far
        long long sum = 0;                                    // sum of the heap
        vector<long long> ans(n);
        for (int i = 0; i < n; ) {
            int j = i;
            while (j < n && nums1[idx[j]] == nums1[idx[i]]) j++;     // group of equal nums1
            for (int t = i; t < j; t++) ans[idx[t]] = sum;           // only strictly smaller ones count
            for (int t = i; t < j; t++) {                            // now add the group
                heap.push(nums2[idx[t]]); sum += nums2[idx[t]];
                if ((int)heap.size() > k) { sum -= heap.top(); heap.pop(); }
            }
            i = j;
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, vector<int> b, int k, vector<long long> exp) { auto r = Solution().findMaxSum(a, b, k); if (r != exp) { ok = false; printf("FAIL 3478\n"); } };
    chk({4,2,1,5,3}, {10,20,30,40,50}, 2, {80,30,0,80,50}); chk({2,2,2,2}, {3,1,2,3}, 1, {0,0,0,0});
    mt19937 rng(16);
    for (int t = 0; t < 400; t++) {   // brute: for each i sort the eligible nums2 values
        int n = rng() % 8 + 1, k = rng() % n + 1; vector<int> a(n), b(n); for (int i = 0; i < n; i++) { a[i] = rng() % 4 + 1; b[i] = rng() % 10 + 1; }
        vector<long long> e(n);
        for (int i = 0; i < n; i++) { vector<int> c; for (int j = 0; j < n; j++) if (a[j] < a[i]) c.push_back(b[j]); sort(c.rbegin(), c.rend()); for (int j = 0; j < min(k, (int)c.size()); j++) e[i] += c[j]; }
        chk(a, b, k, e);
    }
    if (ok) puts("OK 3478");
}
