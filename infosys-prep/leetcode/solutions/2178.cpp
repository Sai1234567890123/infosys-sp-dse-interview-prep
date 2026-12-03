// LC 2178 Maximum Split of Positive Even Integers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> maximumEvenSplit(long long finalSum) {
        if (finalSum % 2) return {};               // a sum of even numbers is even
        vector<long long> res;
        long long next = 2;
        while (finalSum >= next) {                 // take the smallest unused even number
            res.push_back(next);
            finalSum -= next;
            next += 2;
        }
        res.back() += finalSum;                    // leftover (< next) goes on the largest -> still unique
        return res;
    }
};
// ---- tests ----
// brute: largest count of distinct positive even numbers summing to s (0/1 knapsack on counts)
int bruteCount(int s) {
    if (s % 2) return 0;
    vector<int> best(s + 1, INT_MIN); best[0] = 0;
    for (int e = 2; e <= s; e += 2) for (int v = s; v >= e; v--) if (best[v - e] != INT_MIN) best[v] = max(best[v], best[v - e] + 1);
    return best[s] == INT_MIN ? 0 : best[s];
}
bool valid(long long s, vector<long long> r, int cnt) {
    if ((int)r.size() != cnt) return false;
    long long sum = 0; set<long long> u;
    for (long long x : r) { if (x <= 0 || x % 2) return false; sum += x; u.insert(x); }
    return u.size() == r.size() && (r.empty() || sum == s);
}
int main() {
    bool ok = true;
    ok &= valid(12, Solution().maximumEvenSplit(12), 3);
    ok &= Solution().maximumEvenSplit(7).empty();
    ok &= valid(28, Solution().maximumEvenSplit(28), 4);
    for (int s = 1; s <= 300 && ok; s++) if (!valid(s, Solution().maximumEvenSplit(s), bruteCount(s))) ok = false;
    { long long s = 10000000000LL; auto r = Solution().maximumEvenSplit(s); long long k = 0; while ((k + 1) * (k + 2) <= s) k++; ok &= valid(s, r, (int)k); }
    cout << (ok ? "OK 2178" : "FAIL 2178") << "\n";
}
