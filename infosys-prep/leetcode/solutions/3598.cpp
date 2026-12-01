// LC 3598 Longest Common Prefix Between Adjacent Strings After Removals
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static int lcp(const string& a, const string& b) {
        int i = 0;
        while (i < (int)a.size() && i < (int)b.size() && a[i] == b[i]) i++;
        return i;
    }
public:
    vector<int> longestCommonPrefix(vector<string>& words) {
        int n = words.size();
        if (n == 1) return {0};
        vector<int> p(n - 1);                          // p[j] = lcp(words[j], words[j+1])
        for (int j = 0; j + 1 < n; j++) p[j] = lcp(words[j], words[j + 1]);
        vector<int> pre(n, 0), suf(n + 1, 0);          // pre[j] = max p[0..j-1], suf[j] = max p[j..n-2]
        for (int j = 0; j + 1 < n; j++) pre[j + 1] = max(pre[j], p[j]);
        for (int j = n - 2; j >= 0; j--) suf[j] = max(suf[j + 1], p[j]);
        vector<int> ans(n);
        for (int i = 0; i < n; i++) {
            int best = 0;
            if (i >= 1) best = max(best, pre[i - 1]);  // pairs fully left of i: p[0..i-2]
            if (i + 1 <= n - 1) best = max(best, suf[i + 1]);  // pairs fully right: p[i+1..]
            if (i > 0 && i + 1 < n) best = max(best, lcp(words[i - 1], words[i + 1]));  // new pair
            ans[i] = best;
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<string> w) {
    vector<int> r;
    for (int i = 0; i < (int)w.size(); i++) { vector<string> v = w; v.erase(v.begin() + i); int b = 0;
        for (int j = 0; j + 1 < (int)v.size(); j++) { int k = 0; while (k < (int)v[j].size() && k < (int)v[j + 1].size() && v[j][k] == v[j + 1][k]) k++; b = max(b, k); }
        r.push_back(b); }
    return r;
}
int main() {
    bool ok = true; Solution s;
    vector<string> a = {"jump","run","run","jump","run"}, b = {"dog","racer","car"};
    ok &= s.longestCommonPrefix(a) == vector<int>({3,0,0,3,3}); ok &= s.longestCommonPrefix(b) == vector<int>({0,0,0});
    mt19937 rng(19);
    for (int it = 0; it < 500; it++) {
        int n = rng() % 7 + 1; vector<string> w(n); for (auto& x : w) { int L = rng() % 4 + 1; for (int i = 0; i < L; i++) x += char('a' + rng() % 2); }
        if (s.longestCommonPrefix(w) != brute(w)) ok = false;
    }
    cout << (ok ? "OK 3598" : "FAIL 3598") << endl;
}
