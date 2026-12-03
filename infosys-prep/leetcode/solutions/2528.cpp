// LC 2528 Maximize the Minimum Powered City
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxPower(vector<int>& stations, int r, int k) {
        int n = stations.size();
        vector<long long> pre(n + 1, 0), power(n);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + stations[i];
        for (int i = 0; i < n; i++) power[i] = pre[min(n, i + r + 1)] - pre[max(0, i - r)];
        // can every city reach power >= target using at most k new stations?
        auto can = [&](long long target) {
            vector<long long> diff(n + 1, 0);   // extra power added by new stations (difference array)
            long long add = 0, used = 0;
            for (int i = 0; i < n; i++) {
                add += diff[i];
                long long need = target - power[i] - add;
                if (need > 0) {
                    used += need;
                    if (used > k) return false;
                    // greedy: put them as far right as possible (city i + r) to cover the most future cities
                    add += need;
                    diff[min(n, i + 2 * r + 1)] -= need;
                }
            }
            return true;
        };
        long long lo = *min_element(power.begin(), power.end()), hi = lo + k;
        while (lo < hi) {   // largest target that is feasible
            long long mid = lo + (hi - lo + 1) / 2;
            if (can(mid)) lo = mid; else hi = mid - 1;
        }
        return lo;
    }
};
// ---- tests ----
long long bestB;
void rec(vector<int>& s, int i, int k, int r) {
    int n = s.size();
    if (i == n - 1 || k == 0) {
        if (i == n - 1) s[i] += k;
        long long mn = LLONG_MAX;
        for (int c = 0; c < n; c++) { long long p = 0; for (int j = max(0, c - r); j <= min(n - 1, c + r); j++) p += s[j]; mn = min(mn, p); }
        bestB = max(bestB, mn);
        if (i == n - 1) s[i] -= k;
        return;
    }
    for (int x = 0; x <= k; x++) { s[i] += x; rec(s, i + 1, k - x, r); s[i] -= x; }
}
int main() {
    bool ok = true;
    vector<int> a = {1,2,4,5,0}, b = {4,4,4,4};
    if (Solution().maxPower(a, 1, 2) != 5) { ok = false; cout << "FAIL 2528 ex1\n"; }
    if (Solution().maxPower(b, 0, 3) != 4) { ok = false; cout << "FAIL 2528 ex2\n"; }
    mt19937 rng(17);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 5 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 5;
        int r = rng() % n, k = rng() % 5;
        bestB = 0; rec(v, 0, k, r);
        if (bestB != Solution().maxPower(v, r, k)) { ok = false; cout << "FAIL 2528 brute\n"; }
    }
    if (ok) cout << "OK 2528\n";
}
