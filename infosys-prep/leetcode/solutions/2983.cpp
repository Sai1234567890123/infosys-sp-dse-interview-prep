// LC 2983 Palindrome Rearrangement Queries
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // P[c][i] = count of letter c in the first i characters
    static array<int,26> cnt(const vector<array<int,26>>& P, int l, int r) {
        array<int,26> res{};
        if (l > r) return res;
        for (int c = 0; c < 26; c++) res[c] = P[r + 1][c] - P[l][c];
        return res;
    }
    // X may rearrange [a,b], Y may rearrange [c,d], and a <= c. Can X == Y on the union?
    static bool fits(const vector<array<int,26>>& PX, const vector<array<int,26>>& PY, int a, int b, int c, int d) {
        if (b < c)                                   // disjoint: each block must match the other side alone
            return cnt(PX, a, b) == cnt(PY, a, b) && cnt(PY, c, d) == cnt(PX, c, d);
        if (d <= b)                                  // Y's block inside X's block: X can copy anything
            return cnt(PX, a, b) == cnt(PY, a, b);
        // partial overlap a <= c <= b < d
        auto xa = cnt(PX, a, b), need1 = cnt(PY, a, c - 1);   // X must cover Y's fixed part [a,c-1]
        auto yb = cnt(PY, c, d), need2 = cnt(PX, b + 1, d);   // Y must cover X's fixed part [b+1,d]
        for (int ch = 0; ch < 26; ch++) {
            int restX = xa[ch] - need1[ch], restY = yb[ch] - need2[ch];
            if (restX < 0 || restY < 0 || restX != restY) return false;  // leftovers fill the overlap
        }
        return true;
    }
public:
    vector<bool> canMakePalindromeQueries(string s, vector<vector<int>>& queries) {
        int n = s.size(), h = n / 2;
        // L = left half, R = right half read backwards; palindrome <=> L == R
        string L = s.substr(0, h), R(s.rbegin(), s.rbegin() + h);
        vector<array<int,26>> PL(h + 1), PR(h + 1);
        vector<int> mis(h + 1, 0);                   // prefix count of positions where L != R
        PL[0].fill(0); PR[0].fill(0);
        for (int i = 0; i < h; i++) {
            PL[i + 1] = PL[i]; PL[i + 1][L[i] - 'a']++;
            PR[i + 1] = PR[i]; PR[i + 1][R[i] - 'a']++;
            mis[i + 1] = mis[i] + (L[i] != R[i]);
        }
        auto bad = [&](int l, int r) { return l > r ? 0 : mis[r + 1] - mis[l]; };
        vector<bool> ans;
        for (auto& q : queries) {
            int a = q[0], b = q[1], c = n - 1 - q[3], d = n - 1 - q[2];   // mirror [c,d] into L's indices
            // every mismatch must lie inside one of the two rearrangeable blocks
            int outside = bad(0, h - 1) - bad(a, b) - bad(c, d) + bad(max(a, c), min(b, d));
            if (outside > 0) { ans.push_back(false); continue; }
            ans.push_back(a <= c ? fits(PL, PR, a, b, c, d) : fits(PR, PL, c, d, a, b));
        }
        return ans;
    }
};
// ---- tests ----
bool brute(string s, int a, int b, int c, int d) {
    string x = s.substr(a, b - a + 1), y = s.substr(c, d - c + 1);
    sort(x.begin(), x.end());
    do {
        string z = y; sort(z.begin(), z.end());
        do {
            string t = s; t.replace(a, x.size(), x); t.replace(c, z.size(), z);
            if (t == string(t.rbegin(), t.rend())) return true;
        } while (next_permutation(z.begin(), z.end()));
    } while (next_permutation(x.begin(), x.end()));
    return false;
}
int main() {
    bool ok = true;
    { vector<vector<int>> q{{1,1,3,5},{0,2,5,5}}; ok &= Solution().canMakePalindromeQueries("abcabc", q) == vector<bool>({true,true}); }
    { vector<vector<int>> q{{0,2,7,9}}; ok &= Solution().canMakePalindromeQueries("abbcdecbba", q) == vector<bool>({false}); }
    { vector<vector<int>> q{{1,2,4,5}}; ok &= Solution().canMakePalindromeQueries("acbcab", q) == vector<bool>({true}); }
    if (!ok) { cout << "FAIL 2983 examples\n"; return 0; }
    mt19937 rng(79);
    for (int it = 0; it < 600; it++) {
        int h = 1 + rng() % 4, n = 2 * h, k = 1 + rng() % 3; string s(n, 'a');
        if (it % 2) { for (int i = 0; i < h; i++) s[i] = s[n - 1 - i] = 'a' + rng() % k;   // near-palindrome
            for (int t = rng() % 3; t > 0; t--) swap(s[rng() % n], s[rng() % n]); }
        else for (auto &ch : s) ch = 'a' + rng() % k;
        int a = rng() % h, b = a + rng() % (h - a), c = h + rng() % h, d = c + rng() % (n - c);
        vector<vector<int>> q{{a, b, c, d}};
        if (Solution().canMakePalindromeQueries(s, q)[0] != brute(s, a, b, c, d)) { cout << "FAIL 2983 brute " << s << "\n"; return 0; }
    }
    cout << "OK 2983\n";
}
