// LC 1898 Maximum Number of Removable Characters
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumRemovals(string s, string p, vector<int>& removable) {
        int n = s.size();
        vector<int> removedAt(n, INT_MAX);            // removedAt[i] = step when index i is removed
        for (int t = 0; t < (int)removable.size(); t++) removedAt[removable[t]] = t;
        // after the first k removals, is p still a subsequence? (two pointers)
        auto ok = [&](int k) {
            size_t j = 0;
            for (int i = 0; i < n && j < p.size(); i++)
                if (removedAt[i] >= k && s[i] == p[j]) j++;
            return j == p.size();
        };
        int lo = 0, hi = removable.size();            // ok(k) is monotone: more removals never help
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (ok(mid)) lo = mid; else hi = mid - 1;
        }
        return lo;
    }
};
// ---- tests ----
int brute(string s, string p, vector<int> r) {
    int best = 0;
    for (size_t k = 0; k <= r.size(); k++) {
        string t = s; for (size_t i = 0; i < k; i++) t[r[i]] = '#';
        size_t j = 0; for (char c : t) if (j < p.size() && c == p[j]) j++;
        if (j == p.size()) best = k; else break;
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> r{3,1,0}; ok &= Solution().maximumRemovals("abcacb", "ab", r) == 2; }
    { vector<int> r{3,2,1,4,5,6}; ok &= Solution().maximumRemovals("abcbddddd", "abcd", r) == 1; }
    { vector<int> r{0,1,2,3,4}; ok &= Solution().maximumRemovals("abcab", "abc", r) == 0; }
    mt19937 rng(31);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; string s(n, 'a'); for (auto& c : s) c = 'a' + rng() % 3;
        string p; for (char c : s) if (rng() % 3 == 0) p += c; if (p.empty()) p = s.substr(0, 1);
        vector<int> idx(n); iota(idx.begin(), idx.end(), 0); shuffle(idx.begin(), idx.end(), rng); idx.resize(rng() % n);
        if (Solution().maximumRemovals(s, p, idx) != brute(s, p, idx)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1898" : "FAIL 1898") << "\n";
}
