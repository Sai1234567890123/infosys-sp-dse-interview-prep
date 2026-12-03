// LC 3388 Count Beautiful Splits in an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // z[i] = length of the longest common prefix of a and a[i..]; z[0] = n
    static vector<int> zfunc(const int* a, int n) {
        vector<int> z(n, 0);
        if (n == 0) return z;
        z[0] = n;
        for (int i = 1, l = 0, r = 0; i < n; i++) {
            if (i < r) z[i] = min(r - i, z[i - l]);
            while (i + z[i] < n && a[z[i]] == a[i + z[i]]) z[i]++;
            if (i + z[i] > r) { l = i; r = i + z[i]; }
        }
        return z;
    }
public:
    int beautifulSplits(vector<int>& nums) {
        int n = nums.size(), ans = 0;
        vector<int> z0 = zfunc(nums.data(), n);             // lcp(0, i)
        // nums1 = [0,i), nums2 = [i,j), nums3 = [j,n)
        for (int i = 1; i + 1 < n; i++) {
            vector<int> zi = zfunc(nums.data() + i, n - i);  // zi[t] = lcp(i, i+t)
            for (int j = i + 1; j < n; j++) {
                int len2 = j - i;
                bool c1 = len2 >= i && z0[i] >= i;           // nums1 is a prefix of nums2
                bool c2 = n - j >= len2 && zi[len2] >= len2; // nums2 is a prefix of nums3
                if (c1 || c2) ans++;
            }
        }
        return ans;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size(), c = 0;
    auto isPre = [&](int s1, int l1, int s2, int l2) {
        if (l1 > l2) return false;
        for (int t = 0; t < l1; t++) if (a[s1 + t] != a[s2 + t]) return false;
        return true;
    };
    for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++)
        if (isPre(0, i, i, j - i) || isPre(i, j - i, j, n - j)) c++;
    return c;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>, int>> tests = {{{1,1,2,1}, 2}, {{1,2,3,4}, 0}, {{1}, 0}};
    for (auto& [a, exp] : tests) {
        int got = Solution().beautifulSplits(a);
        if (got != exp) { ok = false; cout << "FAIL 3388 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(3388);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 2;
        int g = Solution().beautifulSplits(a), b = brute(a);
        if (g != b) { ok = false; cout << "FAIL 3388 random got " << g << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 3388\n";
}
