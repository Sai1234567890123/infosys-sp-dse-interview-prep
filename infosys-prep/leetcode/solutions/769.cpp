// LC 769 Max Chunks To Make Sorted
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxChunksToSorted(vector<int>& arr) {
        int chunks = 0, mx = 0;
        for (int i = 0; i < (int)arr.size(); i++) {
            mx = max(mx, arr[i]);
            // prefix 0..i holds exactly the values 0..i iff its max is i -> we can cut here
            if (mx == i) chunks++;
        }
        return chunks;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size(), best = 0;
    for (int cuts = 0; cuts < (1 << (n - 1)); cuts++) {   // bit i set = cut after index i
        vector<int> b = a; int st = 0, cnt = 0;
        for (int i = 0; i < n; i++) if (i == n - 1 || (cuts >> i & 1)) { sort(b.begin() + st, b.begin() + i + 1); st = i + 1; cnt++; }
        if (is_sorted(b.begin(), b.end())) best = max(best, cnt);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{4,3,2,1,0}; ok &= Solution().maxChunksToSorted(a) == 1; }
    { vector<int> a{1,0,2,3,4}; ok &= Solution().maxChunksToSorted(a) == 4; }
    mt19937 rng(22);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 9; vector<int> a(n); iota(a.begin(), a.end(), 0); shuffle(a.begin(), a.end(), rng);
        if (rng() % 2) for (int s = 0; s < 3; s++) { int i = rng() % n; if (i + 1 < n) swap(a[i], a[i + 1]); }   // mix in near-sorted cases
        if (Solution().maxChunksToSorted(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 769" : "FAIL 769") << "\n";
}
