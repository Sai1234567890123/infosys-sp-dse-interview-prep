// LC 2386 Find the K-Sum of an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long kSum(vector<int>& nums, int k) {
        int n = nums.size();
        long long maxSum = 0;                    // largest subsequence sum = sum of positives
        vector<long long> a(n);
        for (int i = 0; i < n; i++) {
            if (nums[i] > 0) maxSum += nums[i];
            a[i] = llabs((long long)nums[i]);    // dropping a positive or adding a negative costs |x|
        }
        sort(a.begin(), a.end());
        // find the k-th smallest subset sum of a (the empty set, cost 0, is the 1st)
        using P = pair<long long, int>;
        priority_queue<P, vector<P>, greater<P>> pq;
        pq.push({a[0], 0});
        long long cost = 0;
        for (int step = 1; step < k; step++) {
            auto [s, i] = pq.top(); pq.pop();
            cost = s;
            if (i + 1 < n) {
                pq.push({s + a[i + 1], i + 1});            // also take a[i+1]
                pq.push({s - a[i] + a[i + 1], i + 1});     // replace a[i] by a[i+1]
            }
        }
        return maxSum - cost;
    }
};
// ---- tests ----
long long brute(vector<int> a, int k) {
    int n = a.size();
    vector<long long> s;
    for (int m = 0; m < (1 << n); m++) { long long t = 0; for (int i = 0; i < n; i++) if (m >> i & 1) t += a[i]; s.push_back(t); }
    sort(s.rbegin(), s.rend());
    return s[k - 1];
}
int main() {
    bool ok = true;
    { vector<int> a{2,4,-2}; long long r = Solution().kSum(a, 5); if (r != 2) { ok = false; cout << "FAIL 2386 ex1 got " << r << "\n"; } }
    { vector<int> a{1,-2,3,4,-10,12}; long long r = Solution().kSum(a, 16); if (r != 10) { ok = false; cout << "FAIL 2386 ex2 got " << r << "\n"; } }
    mt19937 rng(3);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10;
        vector<int> a(n); for (auto& x : a) x = (int)(rng() % 21) - 10;
        int k = 1 + rng() % (1 << n);
        vector<int> c = a;
        long long r = Solution().kSum(c, k), b = brute(a, k);
        if (r != b) { ok = false; cout << "FAIL 2386 brute got " << r << " want " << b << "\n"; }
    }
    cout << (ok ? "OK 2386" : "FAIL 2386") << "\n";
}
