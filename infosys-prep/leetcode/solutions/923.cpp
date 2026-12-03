// LC 923 3Sum With Multiplicity
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int threeSumMulti(vector<int>& arr, int target) {
        const long long MOD = 1e9 + 7;
        long long c[101] = {0};                     // c[v] = how many times value v appears
        for (int x : arr) c[x]++;
        long long ans = 0;
        for (int x = 0; x <= 100; x++)
            for (int y = x; y <= 100; y++) {
                int z = target - x - y;
                if (z < y || z > 100) continue;     // enforce x <= y <= z so each value triple is counted once
                if (x == y && y == z) ans += c[x] * (c[x] - 1) * (c[x] - 2) / 6;   // choose 3 equal
                else if (x == y) ans += c[x] * (c[x] - 1) / 2 * c[z];             // choose 2 x, 1 z
                else if (y == z) ans += c[x] * (c[y] * (c[y] - 1) / 2);           // choose 1 x, 2 y
                else ans += c[x] * c[y] * c[z];
                ans %= MOD;
            }
        return ans;
    }
};
// ---- tests ----
long long brute(const vector<int>& a, int t) {
    long long c = 0; int n = a.size();
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++) if (a[i] + a[j] + a[k] == t) c++;
    return c % 1000000007;
}
int main() {
    bool ok = true;
    { vector<int> a{1,1,2,2,3,3,4,4,5,5}; ok &= Solution().threeSumMulti(a, 8) == 20; }
    { vector<int> a{1,1,2,2,2,2}; ok &= Solution().threeSumMulti(a, 5) == 12; }
    { vector<int> a{2,1,3}; ok &= Solution().threeSumMulti(a, 6) == 1; }
    { vector<int> a(3000, 0); ok &= Solution().threeSumMulti(a, 0) == (int)(3000LL * 2999 * 2998 / 6 % 1000000007); }
    mt19937 rng(22);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 3 + rng() % 12; vector<int> a(n); for (auto& x : a) x = rng() % 6;
        int t = rng() % 16;
        if (Solution().threeSumMulti(a, t) != brute(a, t)) ok = false;
    }
    cout << (ok ? "OK 923" : "FAIL 923") << "\n";
}
