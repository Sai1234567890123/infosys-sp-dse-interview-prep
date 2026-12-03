// LC 2040 Kth Smallest Product of Two Sorted Arrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static long long floorDiv(long long x, long long a) {   // floor(x / a), correct for negatives
        long long q = x / a;
        if (x % a != 0 && ((x < 0) != (a < 0))) q--;
        return q;
    }
    static long long ceilDiv(long long x, long long a) {    // ceil(x / a), correct for negatives
        long long q = x / a;
        if (x % a != 0 && ((x < 0) == (a < 0))) q++;
        return q;
    }
    // number of pairs (i, j) with nums1[i] * nums2[j] <= x
    static long long countLE(const vector<int>& A, const vector<int>& B, long long x) {
        long long cnt = 0;
        for (int a : A) {
            if (a > 0) {        // a*b <= x  <=>  b <= floor(x/a): a prefix of sorted B
                cnt += upper_bound(B.begin(), B.end(), floorDiv(x, a)) - B.begin();
            } else if (a < 0) { // dividing by a negative flips: b >= ceil(x/a): a suffix of B
                cnt += B.end() - lower_bound(B.begin(), B.end(), ceilDiv(x, a));
            } else {            // a == 0: product is 0
                if (x >= 0) cnt += B.size();
            }
        }
        return cnt;
    }
public:
    long long kthSmallestProduct(vector<int>& nums1, vector<int>& nums2, long long k) {
        long long lo = -10000000000LL, hi = 10000000000LL;   // products lie in [-1e10, 1e10]
        while (lo < hi) {                            // smallest x with countLE(x) >= k
            long long mid = lo + (hi - lo) / 2;      // lo <= mid < hi, also for negative values
            if (countLE(nums1, nums2, mid) >= k) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
static long long brute(const vector<int>& A, const vector<int>& B, long long k) {
    vector<long long> p;
    for (int a : A) for (int b : B) p.push_back((long long)a * b);
    sort(p.begin(), p.end());
    return p[k - 1];
}
int main() {
    bool ok = true;
    auto check = [&](vector<int> a, vector<int> b, long long k, long long exp, const char* name) {
        Solution s;
        long long got = s.kthSmallestProduct(a, b, k);
        if (got != exp) { ok = false; printf("FAIL 2040 %s got %lld expected %lld\n", name, got, exp); }
    };
    check({2, 5}, {3, 4}, 2, 8, "ex1");
    check({-4, -2, 0, 3}, {2, 4}, 6, 0, "ex2");
    check({-2, -1, 0, 1, 2}, {-3, -1, 2, 4, 5}, 3, -6, "ex3");
    check({-100000, 100000}, {-100000, 100000}, 1, -10000000000LL, "extreme-low");
    check({-100000, 100000}, {-100000, 100000}, 4, 10000000000LL, "extreme-high");
    mt19937 rng(52);
    for (int it = 0; it < 500 && ok; it++) {
        int n1 = rng() % 8 + 1, n2 = rng() % 8 + 1, R = (it % 2) ? 10 : 100000;
        vector<int> a(n1), b(n2);
        for (auto& x : a) x = (int)(rng() % (2 * R + 1)) - R;
        for (auto& x : b) x = (int)(rng() % (2 * R + 1)) - R;
        sort(a.begin(), a.end()); sort(b.begin(), b.end());
        long long k = rng() % (n1 * n2) + 1;
        Solution s;
        long long got = s.kthSmallestProduct(a, b, k), exp = brute(a, b, k);
        if (got != exp) { ok = false; printf("FAIL 2040 brute got %lld expected %lld\n", got, exp); }
    }
    if (ok) printf("OK 2040\n");
}
