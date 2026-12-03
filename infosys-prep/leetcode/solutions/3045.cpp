// LC 3045 Count Prefix and Suffix Pairs II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countPrefixSuffixPairs(vector<string>& words) {
        // trie keyed by the pair (w[t], w[len-1-t]): a word is prefix AND suffix of w
        // exactly when its pair sequence is a prefix of w's pair sequence
        vector<map<int,int>> ch(1);
        vector<int> endCnt(1, 0);
        long long ans = 0;
        for (auto& w : words) {
            int u = 0, L = w.size();
            for (int t = 0; t < L; t++) {
                int key = (w[t] - 'a') * 26 + (w[L - 1 - t] - 'a');
                auto it = ch[u].find(key);
                if (it == ch[u].end()) { ch[u][key] = ch.size(); ch.push_back({}); endCnt.push_back(0); u = ch.size() - 1; }
                else u = it->second;
                ans += endCnt[u];               // earlier words ending here match w
            }
            endCnt[u]++;
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<string> w{"a","aba","ababa","aa"}; ok &= Solution().countPrefixSuffixPairs(w) == 4; }
    { vector<string> w{"pa","papa","ma","mama"}; ok &= Solution().countPrefixSuffixPairs(w) == 2; }
    { vector<string> w{"abab","ab"}; ok &= Solution().countPrefixSuffixPairs(w) == 0; }
    mt19937 rng(3045);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8; vector<string> w(n);
        for (auto& s : w) { int L = 1 + rng() % 5; s = ""; for (int i = 0; i < L; i++) s += char('a' + rng() % 2); }
        long long e = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
            auto& a = w[i]; auto& b = w[j];
            if (a.size() <= b.size() && b.compare(0, a.size(), a) == 0 && b.compare(b.size() - a.size(), a.size(), a) == 0) e++;
        }
        if (Solution().countPrefixSuffixPairs(w) != e) { ok = false; cout << "FAIL 3045 brute\n"; }
    }
    cout << (ok ? "OK 3045" : "FAIL 3045") << "\n";
}
