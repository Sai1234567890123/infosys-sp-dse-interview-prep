// LC 679 24 Game
#include <bits/stdc++.h>
using namespace std;
class Solution {
    const double EPS = 1e-6;
    // pick any two numbers, replace them by one result of + - * /, recurse until one number is left
    bool solve(vector<double>& v) {
        if (v.size() == 1) return fabs(v[0] - 24) < EPS;
        for (size_t i = 0; i < v.size(); i++)
            for (size_t j = 0; j < v.size(); j++) {
                if (i == j) continue;                 // ordered pairs cover a-b, b-a, a/b, b/a
                vector<double> rest;
                for (size_t k = 0; k < v.size(); k++) if (k != i && k != j) rest.push_back(v[k]);
                double a = v[i], b = v[j];
                vector<double> cand = {a + b, a - b, a * b};
                if (fabs(b) > EPS) cand.push_back(a / b);   // real division, never by zero
                for (double c : cand) {
                    rest.push_back(c);
                    if (solve(rest)) return true;
                    rest.pop_back();
                }
            }
        return false;
    }
public:
    bool judgePoint24(vector<int>& cards) {
        vector<double> v(cards.begin(), cards.end());
        return solve(v);
    }
};
// ---- tests ----
// exact check with fractions over all orders, operators and the 5 bracket shapes
typedef pair<long long,long long> Fr;
Fr norm(long long p, long long q) { if (q < 0) p = -p, q = -q; long long g = __gcd(llabs(p), q); if (g == 0) g = 1; return {p / g, q / g}; }
bool apply(Fr a, Fr b, int op, Fr& r) {
    if (op == 0) r = norm(a.first * b.second + b.first * a.second, a.second * b.second);
    else if (op == 1) r = norm(a.first * b.second - b.first * a.second, a.second * b.second);
    else if (op == 2) r = norm(a.first * b.first, a.second * b.second);
    else { if (b.first == 0) return false; r = norm(a.first * b.second, a.second * b.first); }
    return true;
}
bool brute(vector<int> c) {
    sort(c.begin(), c.end());
    do {
        Fr a = {c[0], 1}, b = {c[1], 1}, d = {c[2], 1}, e = {c[3], 1};
        for (int o1 = 0; o1 < 4; o1++) for (int o2 = 0; o2 < 4; o2++) for (int o3 = 0; o3 < 4; o3++) {
            Fr x, y, z; Fr T = {24, 1};
            if (apply(a, b, o1, x) && apply(x, d, o2, y) && apply(y, e, o3, z) && z == T) return true;   // ((ab)c)d
            if (apply(b, d, o2, x) && apply(a, x, o1, y) && apply(y, e, o3, z) && z == T) return true;   // (a(bc))d
            if (apply(a, b, o1, x) && apply(d, e, o3, y) && apply(x, y, o2, z) && z == T) return true;   // (ab)(cd)
            if (apply(b, d, o2, x) && apply(x, e, o3, y) && apply(a, y, o1, z) && z == T) return true;   // a((bc)d)
            if (apply(d, e, o3, x) && apply(b, x, o2, y) && apply(a, y, o1, z) && z == T) return true;   // a(b(cd))
        }
    } while (next_permutation(c.begin(), c.end()));
    return false;
}
int main() {
    bool good = true;
    auto check = [&](vector<int> c, bool exp) {
        bool got = Solution().judgePoint24(c);
        if (got != exp) { good = false; printf("FAIL 679 [%d,%d,%d,%d] got %d\n", c[0], c[1], c[2], c[3], got); }
    };
    check({4,1,8,7}, true);
    check({1,2,1,2}, false);
    check({3,3,8,8}, true);                           // 8 / (3 - 8/3) needs real division
    // exhaustive over every multiset of 4 cards
    for (int a = 1; a <= 9; a++) for (int b = a; b <= 9; b++) for (int c = b; c <= 9; c++) for (int d = c; d <= 9; d++)
        if (good) check({a, b, c, d}, brute({a, b, c, d}));
    if (good) puts("OK 679");
}
