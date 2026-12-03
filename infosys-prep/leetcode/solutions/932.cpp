// LC 932 Beautiful Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> beautifulArray(int n) {
        // odd values first, then even values: odd + even is odd, so it can never equal 2 * middle.
        // Inside each half, x -> 2x-1 and x -> 2x keep a beautiful array beautiful (affine maps).
        vector<int> res = {1};
        while ((int)res.size() < n) {
            vector<int> nxt;
            for (int x : res) if (2 * x - 1 <= n) nxt.push_back(2 * x - 1);   // odds
            for (int x : res) if (2 * x <= n) nxt.push_back(2 * x);           // evens
            res = nxt;
        }
        return res;
    }
};
// ---- tests ----
bool beautiful(const vector<int>& a, int n) {
    if ((int)a.size() != n) return false;
    vector<int> pos(n + 1, -1);
    for (int i = 0; i < n; i++) { if (a[i] < 1 || a[i] > n || pos[a[i]] != -1) return false; pos[a[i]] = i; }
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
        if ((a[i] + a[j]) % 2) continue;
        int p = pos[(a[i] + a[j]) / 2]; if (p > i && p < j) return false;
    }
    return true;
}
int main() {
    bool ok = true;
    ok &= beautiful(Solution().beautifulArray(4), 4);
    ok &= beautiful(Solution().beautifulArray(5), 5);
    for (int n = 1; n <= 300 && ok; n++) if (!beautiful(Solution().beautifulArray(n), n)) { ok = false; cout << "bad n=" << n << "\n"; }
    for (int n : {511, 512, 513, 999, 1000}) if (!beautiful(Solution().beautifulArray(n), n)) { ok = false; cout << "bad n=" << n << "\n"; }
    cout << (ok ? "OK 932" : "FAIL 932") << "\n";
}
