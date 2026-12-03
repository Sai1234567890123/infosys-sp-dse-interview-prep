// LC 2350 Shortest Impossible Sequence of Rolls
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int shortestSequence(vector<int>& rolls, int k) {
        vector<int> seenIn(k + 1, -1);   // seenIn[v] = block id in which v was last seen
        int blocks = 0, distinct = 0;
        for (int r : rolls) {
            if (seenIn[r] != blocks) { seenIn[r] = blocks; distinct++; }
            if (distinct == k) { blocks++; distinct = 0; }   // block complete: every length-(blocks) sequence exists
        }
        return blocks + 1;
    }
};
// ---- tests ----
bool isSub(const vector<int>& seq, const vector<int>& a) {
    size_t p = 0; for (int x : a) if (p < seq.size() && seq[p] == x) p++;
    return p == seq.size();
}
int brute(const vector<int>& a, int k) {
    for (int len = 1;; len++) {
        vector<int> seq(len, 1);
        while (true) {
            if (!isSub(seq, a)) return len;
            int i = 0; while (i < len && seq[i] == k) seq[i++] = 1;
            if (i == len) break;
            seq[i]++;
        }
    }
}
int main() {
    bool ok = true;
    { vector<int> a{4,2,1,2,3,3,2,4,1}; ok &= Solution().shortestSequence(a, 4) == 3; }
    { vector<int> a{1,1,2,2}; ok &= Solution().shortestSequence(a, 2) == 2; }
    { vector<int> a{1,1,3,2,2,2,3,3}; ok &= Solution().shortestSequence(a, 4) == 1; }
    if (!ok) cout << "FAIL 2350 example\n";
    mt19937 rng(29);
    for (int it = 0; it < 400 && ok; it++) {
        int k = 1 + rng() % 3, n = 1 + rng() % 10; vector<int> a(n);
        for (auto &x : a) x = 1 + rng() % k;
        if (Solution().shortestSequence(a, k) != brute(a, k)) { ok = false; cout << "FAIL 2350 brute\n"; }
    }
    if (ok) cout << "OK 2350\n";
}
