// LC 1850 Minimum Adjacent Swaps to Reach the Kth Smallest Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int getMinSwaps(string num, int k) {
        string target = num;
        for (int i = 0; i < k; i++) next_permutation(target.begin(), target.end());   // k-th next larger
        // greedy: fix positions left to right, bringing the nearest matching digit forward
        int swaps = 0, n = num.size();
        for (int i = 0; i < n; i++) {
            if (num[i] == target[i]) continue;
            int j = i + 1;
            while (num[j] != target[i]) j++;            // nearest copy keeps equal digits in order
            for (; j > i; j--) { swap(num[j], num[j - 1]); swaps++; }
        }
        return swaps;
    }
};
// ---- tests ----
int bfs(const string& a, const string& b) {
    map<string, int> d{{a, 0}}; queue<string> q; q.push(a);
    while (!q.empty()) {
        string s = q.front(); q.pop(); if (s == b) return d[s];
        for (size_t i = 0; i + 1 < s.size(); i++) { string t = s; swap(t[i], t[i + 1]); if (!d.count(t)) { d[t] = d[s] + 1; q.push(t); } }
    }
    return -1;
}
int main() {
    bool ok = true;
    ok &= Solution().getMinSwaps("5489355142", 4) == 2;
    ok &= Solution().getMinSwaps("11112", 4) == 4;
    ok &= Solution().getMinSwaps("00123", 1) == 1;
    if (!ok) cout << "FAIL 1850 example\n";
    mt19937 rng(127);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 6; string s(n, '0'); for (auto &c : s) c = '0' + rng() % 4;
        string t = s; int larger = 0; while (next_permutation(t.begin(), t.end())) larger++;   // how many wonderful numbers
        if (larger == 0) continue;
        int k = 1 + rng() % min(larger, 20);
        string tgt = s; for (int i = 0; i < k; i++) next_permutation(tgt.begin(), tgt.end());
        if (Solution().getMinSwaps(s, k) != bfs(s, tgt)) { ok = false; cout << "FAIL 1850 brute " << s << " " << k << "\n"; }
    }
    if (ok) cout << "OK 1850\n";
}
