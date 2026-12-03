// LC 1177 Can Make Palindrome from Substring
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<bool> canMakePaliQueries(string s, vector<vector<int>>& queries) {
        int n = s.size();
        vector<int> pre(n + 1, 0);                     // bit c of pre[i] = parity of letter c in s[0..i-1]
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] ^ (1 << (s[i] - 'a'));
        vector<bool> ans;
        for (auto& q : queries) {
            int odd = __builtin_popcount(pre[q[1] + 1] ^ pre[q[0]]);   // letters with odd count
            ans.push_back(odd / 2 <= q[2]);            // one replacement fixes two odd letters
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> q{{3,3,0},{1,2,0},{0,3,1},{0,3,2},{0,4,1}};
      ok &= Solution().canMakePaliQueries("abcda", q) == vector<bool>({true,false,false,true,true}); }
    { vector<vector<int>> q{{0,1,0},{2,2,1}}; ok &= Solution().canMakePaliQueries("lyb", q) == vector<bool>({false,true}); }
    mt19937 rng(47);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 8; string s(n, 'a'); for (auto& c : s) c = 'a' + rng() % 4;
        int l = rng() % n, r = l + rng() % (n - l), k = rng() % 4;
        string sub = s.substr(l, r - l + 1);
        // brute: try every multiset change? simpler: min replacements = min over palindromes of same length
        // = for each letter count, number of odd counts / 2 (checked by trying all palindromes of length <= 6)
        bool exp = false;
        int len = sub.size();
        if (len <= 6) {
            int half = (len + 1) / 2; long long tot = 1; for (int i = 0; i < half; i++) tot *= 4;
            map<char,int> c0; for (char c : sub) c0[c]++;
            for (long long code = 0; code < tot && !exp; code++) {
                string h; long long cc = code; for (int i = 0; i < half; i++) { h += 'a' + cc % 4; cc /= 4; }
                string pal = h; for (int i = len / 2 - 1; i >= 0; i--) pal += h[i];
                map<char,int> c1; for (char c : pal) c1[c]++;
                int common = 0; for (auto& [ch, f] : c0) common += min(f, c1[ch]);
                if (len - common <= k) exp = true;     // letters not shared must be replaced
            }
        } else continue;
        vector<vector<int>> q{{l, r, k}};
        if (Solution().canMakePaliQueries(s, q)[0] != exp) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1177" : "FAIL 1177") << "\n";
}
