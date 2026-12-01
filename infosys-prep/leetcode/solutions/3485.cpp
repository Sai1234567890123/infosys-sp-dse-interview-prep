// LC 3485 Longest Common Prefix of K Strings After Removal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> longestCommonPrefix(vector<string>& words, int k) {
        int n = words.size();
        vector<int> ans(n, 0);
        if (n - 1 < k) return ans;
        vector<int> ord(n);
        iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](int a, int b) { return words[a] < words[b]; });
        // the best k strings are always k neighbours in sorted order
        vector<int> lcp(max(n - 1, 0));         // lcp[j] = LCP(sorted j, sorted j+1)
        for (int j = 0; j + 1 < n; j++) {
            const string &a = words[ord[j]], &b = words[ord[j + 1]];
            int l = 0; while (l < (int)a.size() && l < (int)b.size() && a[l] == b[l]) l++;
            lcp[j] = l;
        }
        // win(w)[j] = LCP of sorted words j..j+w-1
        auto win = [&](int w) {
            vector<int> r(n - w + 1);
            if (w == 1) { for (int j = 0; j < n; j++) r[j] = words[ord[j]].size(); return r; }
            deque<int> dq;                      // sliding window minimum over w-1 adjacent lcps
            for (int j = 0; j < n - 1; j++) {
                while (!dq.empty() && lcp[dq.back()] >= lcp[j]) dq.pop_back();
                dq.push_back(j);
                if (dq.front() <= j - (w - 1)) dq.pop_front();
                if (j >= w - 2) r[j - (w - 2)] = lcp[dq.front()];
            }
            return r;
        };
        vector<int> W = win(k);
        int m = W.size();
        vector<int> pre(m + 1, 0), suf(m + 2, 0);   // prefix / suffix maxima of k-window values
        for (int j = 0; j < m; j++) pre[j + 1] = max(pre[j], W[j]);
        for (int j = m - 1; j >= 0; j--) suf[j] = max(suf[j + 1], W[j]);
        int big = 0;                            // (k+1)-windows: still k strings after any one removal
        if (k + 1 <= n) for (int v : win(k + 1)) big = max(big, v);
        for (int p = 0; p < n; p++) {
            // k-windows that avoid sorted position p: starts <= p-k or starts >= p+1
            int best = big;
            if (p - k + 1 > 0) best = max(best, pre[p - k + 1]);
            if (p + 1 < m) best = max(best, suf[p + 1]);
            ans[ord[p]] = best;
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(const vector<string>& w, int k) {
    int n = w.size(); vector<int> r(n, 0);
    for (int i = 0; i < n; i++) {
        vector<string> rest; for (int j = 0; j < n; j++) if (j != i) rest.push_back(w[j]);
        if ((int)rest.size() < k) continue;
        int best = 0;
        for (int L = 1; L <= 6; L++) {
            map<string,int> c; for (auto& s : rest) if ((int)s.size() >= L) c[s.substr(0, L)]++;
            for (auto& [s, v] : c) if (v >= k) best = L;
        }
        r[i] = best;
    }
    return r;
}
int main() {
    bool ok = true;
    { vector<string> w{"jump","run","run","jump","run"}; ok &= Solution().longestCommonPrefix(w, 2) == vector<int>({3,4,4,3,4}); }
    { vector<string> w{"dog","racer","car"}; ok &= Solution().longestCommonPrefix(w, 2) == vector<int>({0,0,0}); }
    mt19937 rng(3485);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 7, k = 1 + rng() % n; vector<string> w(n);
        for (auto& s : w) { int L = 1 + rng() % 4; s = ""; for (int i = 0; i < L; i++) s += char('a' + rng() % 2); }
        if (Solution().longestCommonPrefix(w, k) != brute(w, k)) { ok = false; cout << "FAIL 3485 brute\n"; }
    }
    cout << (ok ? "OK 3485" : "FAIL 3485") << "\n";
}
