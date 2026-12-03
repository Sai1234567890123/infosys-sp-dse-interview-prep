// LC 1405 Longest Happy String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string longestDiverseString(int a, int b, int c) {
        vector<pair<int,char>> cnt = {{a, 'a'}, {b, 'b'}, {c, 'c'}};
        string res;
        while (true) {
            sort(cnt.rbegin(), cnt.rend());              // most remaining letter first
            bool placed = false;
            for (auto& [left, ch] : cnt) {
                if (left == 0) break;                    // sorted, so the rest are 0 too
                int L = res.size();
                if (L >= 2 && res[L - 1] == ch && res[L - 2] == ch) continue;  // would make "xxx"
                res += ch;                               // take the most plentiful letter that is allowed
                left--;
                placed = true;
                break;
            }
            if (!placed) break;                          // nothing can be added any more
        }
        return res;
    }
};
// ---- tests ----
// brute: memoized search for the maximum possible length
map<array<int,5>, int> memo;
int best(int a, int b, int c, int last, int run) {
    array<int,5> key{a, b, c, last, run};
    auto it = memo.find(key); if (it != memo.end()) return it->second;
    int r = 0, cnt[3] = {a, b, c};
    for (int ch = 0; ch < 3; ch++) if (cnt[ch] > 0 && !(ch == last && run == 2)) {
        int nc[3] = {cnt[0], cnt[1], cnt[2]}; nc[ch]--;
        r = max(r, 1 + best(nc[0], nc[1], nc[2], ch, ch == last ? run + 1 : 1));
    }
    return memo[key] = r;
}
bool valid(const string& s, int a, int b, int c) {
    int cnt[3] = {0, 0, 0};
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] < 'a' || s[i] > 'c') return false;
        cnt[s[i] - 'a']++;
        if (i >= 2 && s[i] == s[i-1] && s[i] == s[i-2]) return false;
    }
    return cnt[0] <= a && cnt[1] <= b && cnt[2] <= c;
}
int main() {
    bool ok = true;
    { string r = Solution().longestDiverseString(1, 1, 7); if (!valid(r, 1, 1, 7) || r.size() != 8) { ok = false; cout << "ex1 got " << r << "\n"; } }
    { string r = Solution().longestDiverseString(7, 1, 0); if (r != "aabaa") { ok = false; cout << "ex2 got " << r << "\n"; } }
    for (int a = 0; a <= 7 && ok; a++) for (int b = 0; b <= 7; b++) for (int c = 0; c <= 7; c++) {
        if (a + b + c == 0) continue;
        string r = Solution().longestDiverseString(a, b, c);
        if (!valid(r, a, b, c) || (int)r.size() != best(a, b, c, -1, 0)) { ok = false; cout << "brute fail " << a << b << c << "\n"; }
    }
    cout << (ok ? "OK 1405" : "FAIL 1405") << "\n";
}
