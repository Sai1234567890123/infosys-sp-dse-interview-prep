// LC 1362 Closest Divisors
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> closestDivisors(int num) {
        // the closer d is to sqrt(N), the closer d and N/d are; scan d downward from sqrt(num+2)
        int d = (int)sqrt((double)num + 2);
        while ((long long)d * d > (long long)num + 2) d--;   // guard against rounding
        for (; d >= 1; d--) {
            if ((num + 1) % d == 0) return {d, (num + 1) / d};
            if ((num + 2) % d == 0) return {d, (num + 2) / d};
        }
        return {};   // never reached: d = 1 always divides
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto check = [](int num, vector<int> r) {   // valid pair with the smallest possible difference
        if (r.size() != 2) return false;
        long long p = (long long)r[0] * r[1];
        if (p != num + 1LL && p != num + 2LL) return false;
        int best = INT_MAX;
        for (long long N : {num + 1LL, num + 2LL}) for (long long d = 1; d * d <= N; d++) if (N % d == 0) best = min(best, (int)(N / d - d));
        return abs(r[0] - r[1]) == best;
    };
    { auto r = Solution().closestDivisors(8); sort(r.begin(), r.end()); ok &= r == vector<int>({3, 3}); }
    { auto r = Solution().closestDivisors(123); sort(r.begin(), r.end()); ok &= r == vector<int>({5, 25}); }
    { auto r = Solution().closestDivisors(999); sort(r.begin(), r.end()); ok &= r == vector<int>({25, 40}); }
    for (int num = 1; num <= 3000 && ok; num++) ok &= check(num, Solution().closestDivisors(num));
    ok &= check(1000000000, Solution().closestDivisors(1000000000));
    ok &= check(999999999, Solution().closestDivisors(999999999));
    cout << (ok ? "OK 1362" : "FAIL 1362") << "\n";
}
