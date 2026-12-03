// LC 1718 Construct the Lexicographically Largest Valid Sequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int n;
    vector<int> res;
    vector<bool> used;
    bool place(int pos) {
        if (pos == (int)res.size()) return true;
        if (res[pos]) return place(pos + 1);              // already filled by a partner copy
        for (int v = n; v >= 1; v--) {                    // try big numbers first -> first full fill is the largest
            if (used[v]) continue;
            int other = v == 1 ? pos : pos + v;           // second copy sits v steps later
            if (v > 1 && (other >= (int)res.size() || res[other])) continue;
            used[v] = true; res[pos] = v; res[other] = v;
            if (place(pos + 1)) return true;
            used[v] = false; res[pos] = 0; res[other] = 0;   // undo
        }
        return false;
    }
public:
    vector<int> constructDistancedSequence(int n) {
        this->n = n;
        res.assign(2 * n - 1, 0); used.assign(n + 1, false);
        place(0);
        return res;
    }
};
// ---- tests ----
bool valid(const vector<int>& a, int n) {
    if ((int)a.size() != 2 * n - 1) return false;
    for (int v = 1; v <= n; v++) {
        vector<int> p; for (int i = 0; i < (int)a.size(); i++) if (a[i] == v) p.push_back(i);
        if (v == 1 ? p.size() != 1 : (p.size() != 2 || p[1] - p[0] != v)) return false;
    }
    return true;
}
int main() {
    bool ok = true;
    ok &= Solution().constructDistancedSequence(3) == vector<int>({3,1,2,3,2});
    ok &= Solution().constructDistancedSequence(5) == vector<int>({5,3,1,4,3,5,2,4,2});
    ok &= Solution().constructDistancedSequence(1) == vector<int>({1});
    for (int n = 1; n <= 20 && ok; n++) ok &= valid(Solution().constructDistancedSequence(n), n);
    for (int n = 2; n <= 5 && ok; n++) {                  // brute: largest valid permutation of the multiset
        vector<int> a{1}; for (int v = 2; v <= n; v++) a.push_back(v), a.push_back(v);
        sort(a.rbegin(), a.rend());
        vector<int> best;
        do { if (valid(a, n)) { best = a; break; } } while (prev_permutation(a.begin(), a.end()));
        ok &= Solution().constructDistancedSequence(n) == best;
    }
    cout << (ok ? "OK 1718" : "FAIL 1718") << "\n";
}
