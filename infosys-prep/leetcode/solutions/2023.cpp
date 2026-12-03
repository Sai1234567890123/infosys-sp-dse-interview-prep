// LC 2023 Number of Pairs of Strings With Concatenation Equal to Target
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numOfPairs(vector<string>& nums, string target) {
        unordered_map<string, int> cnt;
        for (auto &s : nums) cnt[s]++;
        int ans = 0, T = target.size();
        for (auto &s : nums) {
            int L = s.size();
            if (L >= T || target.compare(0, L, s) != 0) continue;   // s must be a proper prefix
            string suf = target.substr(L);                          // partner must equal the rest
            auto it = cnt.find(suf);
            if (it == cnt.end()) continue;
            ans += it->second - (suf == s ? 1 : 0);                 // cannot pair s with itself (i != j)
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<string> a, string t) {
    int c = 0;
    for (int i = 0; i < (int)a.size(); i++) for (int j = 0; j < (int)a.size(); j++) if (i != j && a[i] + a[j] == t) c++;
    return c;
}
int main() {
    bool ok = true;
    { vector<string> a{"777","7","77","77"}; ok &= Solution().numOfPairs(a, "7777") == 4; }
    { vector<string> a{"123","4","12","34"}; ok &= Solution().numOfPairs(a, "1234") == 2; }
    { vector<string> a{"1","1","1"}; ok &= Solution().numOfPairs(a, "11") == 6; }
    mt19937 rng(2023);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 7; vector<string> a(n);
        auto rs = [&](int len) { string s; for (int i = 0; i < len; i++) s += char('1' + rng() % 2); return s; };
        for (auto &s : a) s = rs(1 + rng() % 3);
        string t = rs(2 + rng() % 4);
        if (Solution().numOfPairs(a, t) != brute(a, t)) { ok = false; cout << "FAIL 2023 brute\n"; }
    }
    cout << (ok ? "OK 2023" : "FAIL 2023") << "\n";
}
