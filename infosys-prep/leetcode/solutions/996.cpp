// LC 996 Number of Squareful Arrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numSquarefulPerms(vector<int>& nums) {
        sort(nums.begin(), nums.end());               // equal values side by side, to skip duplicates
        n = nums.size();
        used.assign(n, false);
        a = nums;
        return place(0, -1);
    }
private:
    int n;
    vector<int> a;
    vector<bool> used;
    static bool isSquare(long long v) {
        long long r = sqrtl((long double)v);
        while (r * r > v) r--;
        while ((r + 1) * (r + 1) <= v) r++;
        return r * r == v;
    }
    // count ways to fill positions pos..n-1 given the previous value index
    int place(int pos, int prev) {
        if (pos == n) return 1;
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            if (used[i]) continue;
            // among equal values only use the first unused copy -> each distinct permutation once
            if (i > 0 && a[i] == a[i - 1] && !used[i - 1]) continue;
            if (prev >= 0 && !isSquare((long long)a[prev] + a[i])) continue;   // prune early
            used[i] = true;
            cnt += place(pos + 1, i);
            used[i] = false;
        }
        return cnt;
    }
};
// ---- tests ----
int brute(vector<int> a) { // all distinct permutations, check each
    sort(a.begin(), a.end()); int c = 0;
    do {
        bool ok = true;
        for (size_t i = 0; i + 1 < a.size(); i++) { long long s = (long long)a[i] + a[i + 1], r = sqrtl((long double)s); while (r * r > s) r--; while ((r + 1) * (r + 1) <= s) r++; if (r * r != s) ok = false; }
        c += ok;
    } while (next_permutation(a.begin(), a.end()));
    return c;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,17,8},{2,2,2}}; vector<int> out = {2, 1};
    for (int i = 0; i < 2; i++) if (Solution().numSquarefulPerms(in[i]) != out[i]) { ok = false; cout << "FAIL 996 ex" << i + 1 << "\n"; }
    mt19937 rng(18);
    int pool[] = {0, 1, 2, 3, 7, 8, 9, 16, 17, 20, 25, 1000000000};
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 8 + 1; vector<int> a(n); for (auto& x : a) x = pool[rng() % 12];
        if (Solution().numSquarefulPerms(a) != brute(a)) { ok = false; cout << "FAIL 996 brute\n"; }
    }
    if (ok) cout << "OK 996\n";
}
