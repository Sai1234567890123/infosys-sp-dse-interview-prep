// LC 3445 Maximum Difference Between Even and Odd Frequency II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxDifference(string s, int k) {
        int n = s.size(), ans = INT_MIN;
        const int INF = INT_MAX / 2;
        for (char a = '0'; a <= '4'; a++)
            for (char b = '0'; b <= '4'; b++) {
                if (a == b) continue;
                // pa[i], pb[i] = counts of a and b in s[0..i)
                vector<int> pa(n + 1, 0), pb(n + 1, 0);
                for (int i = 0; i < n; i++) { pa[i + 1] = pa[i] + (s[i] == a); pb[i + 1] = pb[i] + (s[i] == b); }
                // best[x][y] = min (pa[l]-pb[l]) over usable left ends l with pa[l]%2==x, pb[l]%2==y
                int best[2][2] = {{INF, INF}, {INF, INF}};
                int l = 0;
                for (int r = k; r <= n; r++) {
                    // left end l is usable if length r-l >= k and b occurs in s[l..r) (pb[l] < pb[r])
                    while (l <= r - k && pb[l] < pb[r]) {
                        int& v = best[pa[l] % 2][pb[l] % 2];
                        v = min(v, pa[l] - pb[l]);
                        l++;
                    }
                    // a odd in window -> parity of pa differs; b even -> parity of pb equal
                    int need = best[1 - pa[r] % 2][pb[r] % 2];
                    if (need != INF) ans = max(ans, pa[r] - pb[r] - need);
                }
            }
        return ans;
    }
};
// ---- tests ----
int brute(const string& s, int k) {
    int n = s.size(), ans = INT_MIN;
    for (int i = 0; i < n; i++) {
        int cnt[5] = {0};
        for (int j = i; j < n; j++) {
            cnt[s[j] - '0']++;
            if (j - i + 1 < k) continue;
            for (int a = 0; a < 5; a++) for (int b = 0; b < 5; b++)
                if (cnt[a] % 2 == 1 && cnt[b] > 0 && cnt[b] % 2 == 0) ans = max(ans, cnt[a] - cnt[b]);
        }
    }
    return ans;
}
int main() {
    bool ok = true;
    vector<string> in = {"12233", "1122211", "110"}; vector<int> ks = {4, 3, 3}, out = {-1, 1, -1};
    for (int i = 0; i < 3; i++) if (Solution().maxDifference(in[i], ks[i]) != out[i]) { ok = false; cout << "FAIL 3445 ex" << i + 1 << "\n"; }
    mt19937 rng(4);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 14 + 3, d = rng() % 4 + 2; string s(n, '0'); for (auto& c : s) c = '0' + rng() % d;
        int k = rng() % n + 1;
        int b = brute(s, k); if (b == INT_MIN) continue;   // input guarantees a valid substring exists
        if (Solution().maxDifference(s, k) != b) { ok = false; cout << "FAIL 3445 brute " << s << " " << k << "\n"; }
    }
    if (ok) cout << "OK 3445\n";
}
