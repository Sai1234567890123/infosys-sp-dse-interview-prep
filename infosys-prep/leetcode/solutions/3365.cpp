// LC 3365 Rearrange K Substrings to Form Target String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isPossibleToRearrange(string s, string t, int k) {
        int len = s.size() / k;
        unordered_map<string, int> cnt;               // multiset of s's blocks
        for (int i = 0; i < (int)s.size(); i += len) cnt[s.substr(i, len)]++;
        for (int i = 0; i < (int)t.size(); i += len)  // every block of t must be "used up" from s
            if (--cnt[t.substr(i, len)] < 0) return false;
        return true;
    }
};
// ---- tests ----
bool brute(string s, string t, int k) {
    int len = s.size() / k; vector<int> p(k); iota(p.begin(), p.end(), 0);
    do { string r; for (int i : p) r += s.substr(i * len, len); if (r == t) return true; } while (next_permutation(p.begin(), p.end()));
    return false;
}
int main() {
    bool ok = true;
    ok &= Solution().isPossibleToRearrange("abcd", "cdab", 2) == true;
    ok &= Solution().isPossibleToRearrange("aabbcc", "bbaacc", 3) == true;
    ok &= Solution().isPossibleToRearrange("aabbcc", "bbaacc", 2) == false;
    mt19937 rng(7);
    for (int it = 0; it < 500 && ok; it++) {
        int k = 1 + rng() % 5, len = 1 + rng() % 3; string s;
        for (int i = 0; i < k * len; i++) s += char('a' + rng() % 2);
        string t = s;
        if (rng() % 2) shuffle(t.begin(), t.end(), rng);
        else { vector<string> bl; for (int i = 0; i < k; i++) bl.push_back(s.substr(i * len, len)); shuffle(bl.begin(), bl.end(), rng); t = ""; for (auto& x : bl) t += x; }
        if (Solution().isPossibleToRearrange(s, t, k) != brute(s, t, k)) ok = false;
    }
    cout << (ok ? "OK 3365" : "FAIL 3365") << "\n";
}
