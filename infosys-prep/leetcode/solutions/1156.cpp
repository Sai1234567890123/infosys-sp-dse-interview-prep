// LC 1156 Swap For Longest Repeated Character Substring
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxRepOpt1(string text) {
        int cnt[26] = {0};
        for (char c : text) cnt[c - 'a']++;
        vector<pair<char, int>> runs;                // run-length encoding
        for (char c : text) {
            if (!runs.empty() && runs.back().first == c) runs.back().second++;
            else runs.push_back({c, 1});
        }
        int best = 0;
        for (int i = 0; i < (int)runs.size(); i++) {
            auto [c, len] = runs[i];
            // extend one run by swapping in a same char from elsewhere (if one exists)
            best = max(best, min(len + 1, cnt[c - 'a']));
            // two runs of c separated by exactly one other char: fill the hole
            if (i + 2 < (int)runs.size() && runs[i + 1].second == 1 && runs[i + 2].first == c)
                best = max(best, min(len + runs[i + 2].second + 1, cnt[c - 'a']));
        }
        return best;
    }
};
// ---- tests ----
int longestRun(const string& s) { int b = 0, r = 0; for (int i = 0; i < (int)s.size(); i++) { r = (i && s[i] == s[i-1]) ? r + 1 : 1; b = max(b, r); } return b; }
int brute(string s) { int b = longestRun(s); for (int i = 0; i < (int)s.size(); i++) for (int j = i + 1; j < (int)s.size(); j++) { swap(s[i], s[j]); b = max(b, longestRun(s)); swap(s[i], s[j]); } return b; }
int main() {
    bool ok = true;
    ok &= Solution().maxRepOpt1("ababa") == 3;
    ok &= Solution().maxRepOpt1("aaabaaa") == 6;
    ok &= Solution().maxRepOpt1("aaaaa") == 5;
    mt19937 rng(15);
    for (int t = 0; t < 300 && ok; t++) { int n = 1 + rng() % 9; string s(n, 'a'); for (auto& c : s) c = 'a' + rng() % 3; ok &= Solution().maxRepOpt1(s) == brute(s); }
    puts(ok ? "OK 1156" : "FAIL 1156");
}
