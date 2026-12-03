// LC 2564 Substring XOR Queries
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> substringXorQueries(string s, vector<vector<int>>& queries) {
        int n = s.size();
        unordered_map<int, pair<int,int>> best;   // value -> shortest, then leftmost, [l, r]
        for (int l = 0; l < n; l++) {
            if (s[l] == '0') {                    // a leading zero only helps for the value 0 itself
                if (!best.count(0)) best[0] = {l, l};
                continue;
            }
            long long v = 0;
            for (int r = l; r < n && r < l + 30; r++) {   // values needed are <= 2^30, so 30 bits suffice
                v = v * 2 + (s[r] - '0');
                auto it = best.find((int)v);
                // l increases in the outer loop, so only a strictly shorter length should replace
                if (it == best.end() || r - l < it->second.second - it->second.first)
                    best[(int)v] = {l, r};
            }
        }
        vector<vector<int>> ans;
        for (auto& q : queries) {
            int need = q[0] ^ q[1];                // val ^ first == second  <=>  val == first ^ second
            auto it = best.find(need);
            if (it == best.end()) ans.push_back({-1, -1});
            else ans.push_back({it->second.first, it->second.second});
        }
        return ans;
    }
};
// ---- tests ----
vector<vector<int>> brute(const string& s, const vector<vector<int>>& qs) {
    int n = s.size(); vector<vector<int>> res;
    for (auto &q : qs) {
        long long need = q[0] ^ q[1]; vector<int> b{-1, -1};
        for (int len = 1; len <= n && b[0] < 0; len++) for (int l = 0; l + len <= n; l++) {
            long long v = 0; for (int t = l; t < l + len; t++) v = v * 2 + (s[t] - '0');
            if (v == need) { b = {l, l + len - 1}; break; }
        }
        res.push_back(b);
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<vector<int>> q{{0,5},{1,2}}; ok &= Solution().substringXorQueries("101101", q) == vector<vector<int>>{{0,2},{2,3}}; }
    { vector<vector<int>> q{{12,8}}; ok &= Solution().substringXorQueries("0101", q) == vector<vector<int>>{{-1,-1}}; }
    { vector<vector<int>> q{{4,5}}; ok &= Solution().substringXorQueries("1", q) == vector<vector<int>>{{0,0}}; }
    mt19937 rng(139);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) s += char('0' + rng() % 2);
        vector<vector<int>> q; for (int i = 0; i < 8; i++) q.push_back({(int)(rng() % 64), (int)(rng() % 64)});
        if (Solution().substringXorQueries(s, q) != brute(s, q)) { ok = false; cout << "mismatch " << s << "\n"; }
    }
    cout << (ok ? "OK 2564" : "FAIL 2564") << "\n";
}
