// LC 1574 Shortest Subarray to be Removed to Make Array Sorted
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findLengthOfShortestSubarray(vector<int>& arr) {
        int n = arr.size();
        int r = n - 1;
        while (r > 0 && arr[r - 1] <= arr[r]) r--;   // arr[r..n-1] is the longest sorted suffix
        if (r == 0) return 0;                        // whole array already sorted
        int ans = r;                                 // remove everything before the suffix
        // keep a sorted prefix arr[0..l] and glue it to the suffix starting at the first arr[r] >= arr[l]
        for (int l = 0; l < n; l++) {
            if (l > 0 && arr[l] < arr[l - 1]) break; // prefix stops being sorted
            while (r < n && arr[r] < arr[l]) r++;    // r only moves right as arr[l] grows
            ans = min(ans, r - l - 1);               // remove arr[l+1 .. r-1]
        }
        return ans;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size();
    for (int len = 0; len <= n; len++) for (int i = 0; i + len <= n; i++) {
        vector<int> b; for (int x = 0; x < n; x++) if (x < i || x >= i + len) b.push_back(a[x]);
        if (is_sorted(b.begin(), b.end())) return len;
    }
    return n;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,10,4,2,3,5}; ok &= Solution().findLengthOfShortestSubarray(a) == 3; }
    { vector<int> a{5,4,3,2,1}; ok &= Solution().findLengthOfShortestSubarray(a) == 4; }
    { vector<int> a{1,2,3}; ok &= Solution().findLengthOfShortestSubarray(a) == 0; }
    if (!ok) { cout << "FAIL 1574 examples\n"; return 0; }
    mt19937 rng(137);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = rng() % 6;
        if (Solution().findLengthOfShortestSubarray(a) != brute(a)) { cout << "FAIL 1574 brute\n"; return 0; }
    }
    cout << "OK 1574\n";
}
