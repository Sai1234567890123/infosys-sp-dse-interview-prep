// LC 2179 Count Good Triplets in an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long goodTriplets(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        vector<int> pos2(n);
        for (int i = 0; i < n; i++) pos2[nums2[i]] = i;
        // walk nums1 in order; a[i] = position in nums2 of nums1[i].
        // good triplets = increasing triples in a; count them by their middle element
        vector<int> bit(n + 1, 0);
        auto add = [&](int i) { for (i++; i <= n; i += i & -i) bit[i]++; };
        auto query = [&](int i) { int s = 0; for (i++; i > 0; i -= i & -i) s += bit[i]; return s; };  // count <= i
        long long ans = 0;
        for (int i = 0; i < n; i++) {
            int p = pos2[nums1[i]];
            long long leftSmaller = query(p);              // earlier in nums1 and earlier in nums2
            // later in nums1 and later in nums2: (n-1-p) values after p in nums2,
            // of which (i - leftSmaller) were already seen in nums1
            long long rightLarger = (n - 1 - p) - (i - leftSmaller);
            ans += leftSmaller * rightLarger;
            add(p);
        }
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int>& a, vector<int>& b) {
    int n = a.size(); vector<int> p1(n), p2(n); for (int i = 0; i < n; i++) { p1[a[i]] = i; p2[b[i]] = i; }
    long long c = 0;
    for (int x = 0; x < n; x++) for (int y = 0; y < n; y++) for (int z = 0; z < n; z++)
        if (p1[x] < p1[y] && p1[y] < p1[z] && p2[x] < p2[y] && p2[y] < p2[z]) c++;
    return c;
}
int main() {
    bool ok = true;
    vector<vector<int>> A = {{2,0,1,3},{4,0,1,3,2}}, B = {{0,1,2,3},{4,1,0,2,3}}; vector<long long> out = {1,4};
    for (int i = 0; i < 2; i++) if (Solution().goodTriplets(A[i], B[i]) != out[i]) { ok = false; cout << "FAIL 2179 ex" << i + 1 << "\n"; }
    mt19937 rng(2179);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 10 + 3; vector<int> a(n), b(n); iota(a.begin(), a.end(), 0); iota(b.begin(), b.end(), 0);
        shuffle(a.begin(), a.end(), rng); shuffle(b.begin(), b.end(), rng);
        if (Solution().goodTriplets(a, b) != brute(a, b)) { ok = false; cout << "FAIL 2179 brute\n"; }
    }
    if (ok) cout << "OK 2179\n";
}
