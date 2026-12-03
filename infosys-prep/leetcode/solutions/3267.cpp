// LC 3267 Count Almost Equal Pairs II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countPairs(vector<int>& nums) {
        sort(nums.begin(), nums.end());          // a number is only compared with earlier (not longer) ones
        unordered_map<int, int> seen;            // value -> how many earlier numbers have it
        int ans = 0;
        for (int x : nums) {
            string s = to_string(x);
            int L = s.size();
            auto val = [&]() { int v = 0; for (char c : s) v = v * 10 + (c - '0'); return v; };  // leading zeros allowed
            unordered_set<int> vars{x};          // everything x reaches with at most 2 swaps
            for (int i = 0; i < L; i++)
                for (int j = i + 1; j < L; j++) {
                    swap(s[i], s[j]);
                    vars.insert(val());
                    for (int p = 0; p < L; p++)
                        for (int q = p + 1; q < L; q++) {
                            swap(s[p], s[q]);
                            vars.insert(val());
                            swap(s[p], s[q]);
                        }
                    swap(s[i], s[j]);
                }
            for (int v : vars) {
                auto it = seen.find(v);
                if (it != seen.end()) ans += it->second;
            }
            seen[x]++;
        }
        return ans;
    }
};
// ---- tests ----
// brute: pad both to the same length, BFS up to 2 swaps on the longer one
bool almost(int x, int y) {
    string a = to_string(x), b = to_string(y);
    int L = max(a.size(), b.size());
    a = string(L - a.size(), '0') + a; b = string(L - b.size(), '0') + b;
    set<string> cur{a};
    for (int step = 0; step < 2; step++) {
        set<string> nxt = cur;
        for (auto s : cur) for (int i = 0; i < L; i++) for (int j = i + 1; j < L; j++) { swap(s[i], s[j]); nxt.insert(s); swap(s[i], s[j]); }
        cur = nxt;
    }
    return cur.count(b) > 0;
}
int main() {
    bool ok = true;
    { vector<int> a{1023,2310,2130,213}; int r = Solution().countPairs(a); if (r != 4) { ok = false; cout << "FAIL 3267 ex1 got " << r << "\n"; } }
    { vector<int> a{1,10,100}; int r = Solution().countPairs(a); if (r != 3) { ok = false; cout << "FAIL 3267 ex2 got " << r << "\n"; } }
    mt19937 rng(11);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 12;
        vector<int> a(n);
        for (auto& x : a) { int len = 1 + rng() % 5; x = 0; for (int d = 0; d < len; d++) x = x * 10 + (d == 0 ? 1 + rng() % 3 : rng() % 4); }
        int b = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) b += almost(a[i], a[j]);
        vector<int> c = a;
        int r = Solution().countPairs(c);
        if (r != b) { ok = false; cout << "FAIL 3267 brute got " << r << " want " << b << "\n"; }
    }
    cout << (ok ? "OK 3267" : "FAIL 3267") << "\n";
}
