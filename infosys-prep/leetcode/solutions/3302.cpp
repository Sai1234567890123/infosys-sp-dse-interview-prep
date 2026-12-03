// LC 3302 Find the Lexicographically Smallest Valid Sequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> validSequence(string word1, string word2) {
        int n = word1.size(), m = word2.size();
        // last[j] = largest p such that word2[j..] is an exact subsequence of word1[p..] (-1 if none)
        vector<int> last(m + 1, -1);
        last[m] = n;
        for (int j = m - 1, p = n - 1; j >= 0; j--) {
            while (p >= 0 && word1[p] != word2[j]) p--;
            if (p < 0) break;
            last[j] = p--;
        }
        vector<int> ans;
        bool changed = false;                            // the single allowed mismatch is used up
        for (int i = 0, j = 0; i < n && j < m; i++) {
            if (word1[i] == word2[j]) {                  // matching: taking the earliest index is always safe
                ans.push_back(i); j++;
            } else if (!changed && last[j + 1] >= i + 1) {   // spend the change here only if the rest fits exactly
                ans.push_back(i); j++; changed = true;
            }
        }
        if ((int)ans.size() < m) return {};
        return ans;
    }
};
// ---- tests ----
vector<int> brute(const string& a, const string& b) {   // combinations in lexicographic order, first valid wins
    int n = a.size(), m = b.size(); vector<int> idx(m); iota(idx.begin(), idx.end(), 0);
    while (true) {
        int diff = 0; for (int j = 0; j < m; j++) diff += a[idx[j]] != b[j];
        if (diff <= 1) return idx;
        int j = m - 1; while (j >= 0 && idx[j] == n - m + j) j--;
        if (j < 0) return {};
        idx[j]++; for (int t = j + 1; t < m; t++) idx[t] = idx[t - 1] + 1;
    }
}
int main() {
    bool ok = true;
    ok &= Solution().validSequence("vbcca", "abc") == vector<int>({0,1,2});
    ok &= Solution().validSequence("bacdc", "abc") == vector<int>({1,2,4});
    ok &= Solution().validSequence("aaaaaa", "aaabc").empty();
    ok &= Solution().validSequence("abc", "ab") == vector<int>({0,1});
    mt19937 rng(33);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 10, m = 1 + rng() % (n - 1), A = 1 + rng() % 3;
        string a(n, 'a'), b(m, 'a'); for (auto& c : a) c = 'a' + rng() % A; for (auto& c : b) c = 'a' + rng() % A;
        if (Solution().validSequence(a, b) != brute(a, b)) { ok = false; cout << a << " " << b << "\n"; }
    }
    cout << (ok ? "OK 3302" : "FAIL 3302") << "\n";
}
