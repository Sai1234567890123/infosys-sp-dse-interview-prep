// LC 451 Sort Characters By Frequency
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string frequencySort(string s) {
        vector<int> cnt(128, 0);
        for (unsigned char c : s) cnt[c]++;
        vector<int> chars;                                // characters that occur at least once
        for (int c = 0; c < 128; c++) if (cnt[c]) chars.push_back(c);
        sort(chars.begin(), chars.end(), [&](int a, int b) { return cnt[a] > cnt[b]; });   // most frequent first
        string out;
        out.reserve(s.size());
        for (int c : chars) out.append(cnt[c], (char)c);  // each character as one contiguous block
        return out;
    }
};
// ---- tests ----
// valid: same multiset of characters, equal characters contiguous, block frequencies non-increasing
bool valid(const string &s, const string &t) {
    string a = s, b = t; sort(a.begin(), a.end()); sort(b.begin(), b.end());
    if (a != b) return false;
    set<char> done; int prev = INT_MAX;
    for (size_t i = 0; i < t.size();) {
        size_t j = i; while (j < t.size() && t[j] == t[i]) j++;
        if (done.count(t[i])) return false;
        done.insert(t[i]);
        int len = j - i; if (len > prev) return false; prev = len; i = j;
    }
    return true;
}
int main() {
    bool ok = true;
    { string r = Solution().frequencySort("tree"); ok &= (r == "eert" || r == "eetr"); }
    { string r = Solution().frequencySort("cccaaa"); ok &= (r == "cccaaa" || r == "aaaccc"); }
    { string r = Solution().frequencySort("Aabb"); ok &= (r == "bbAa" || r == "bbaA"); }
    mt19937 rng(451);
    string alpha = "aAbB09z";
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 15; string s; for (int i = 0; i < n; i++) s += alpha[rng() % alpha.size()];
        if (!valid(s, Solution().frequencySort(s))) { ok = false; cout << "FAIL 451 brute " << s << "\n"; }
    }
    cout << (ok ? "OK 451" : "FAIL 451") << "\n";
}
