// LC 1343 Number of Sub-arrays of Size K and Average Greater than or Equal to Threshold
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numOfSubarrays(vector<int>& arr, int k, int threshold) {
        long long need = (long long)k * threshold;   // avg >= t  <=>  sum >= k*t (no division)
        long long sum = 0; int cnt = 0;
        for (int i = 0; i < (int)arr.size(); i++) {
            sum += arr[i];
            if (i >= k) sum -= arr[i - k];           // keep exactly k elements
            if (i >= k - 1 && sum >= need) cnt++;
        }
        return cnt;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    { vector<int> a{2,2,2,2,5,5,5,8}; if (s.numOfSubarrays(a, 3, 4) != 3) ok = false; }
    { vector<int> a{11,13,17,23,29,31,7,5,2,3}; if (s.numOfSubarrays(a, 3, 5) != 6) ok = false; }
    mt19937 rng(16);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 1, k = rng() % n + 1, th = rng() % 10; vector<int> a(n); for (auto &x : a) x = rng() % 15 + 1;
        int e = 0; for (int i = 0; i + k <= n; i++) { int sm = 0; for (int j = i; j < i + k; j++) sm += a[j]; if ((double)sm / k >= th) e++; }
        if (s.numOfSubarrays(a, k, th) != e) ok = false;
    }
    puts(ok ? "OK 1343" : "FAIL 1343");
}
