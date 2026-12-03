// LC 321 Create Maximum Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // Largest subsequence of length t from a (monotonic decreasing stack).
    vector<int> pick(const vector<int>& a, int t) {
        vector<int> st;
        int drop = (int)a.size() - t;           // how many digits we may still throw away
        for (int x : a) {
            while (drop > 0 && !st.empty() && st.back() < x) { st.pop_back(); drop--; }
            st.push_back(x);
        }
        st.resize(t);                            // extra drops come from the tail
        return st;
    }
    // true if a[i..] is lexicographically greater than b[j..]
    bool greater(const vector<int>& a, int i, const vector<int>& b, int j) {
        while (i < (int)a.size() && j < (int)b.size() && a[i] == b[j]) { i++; j++; }
        return j == (int)b.size() || (i < (int)a.size() && a[i] > b[j]);
    }
    vector<int> merge(const vector<int>& a, const vector<int>& b) {
        vector<int> res;
        int i = 0, j = 0;
        while (i < (int)a.size() || j < (int)b.size())
            res.push_back(greater(a, i, b, j) ? a[i++] : b[j++]);  // compare whole suffixes on ties
        return res;
    }
public:
    vector<int> maxNumber(vector<int>& nums1, vector<int>& nums2, int k) {
        int m = nums1.size(), n = nums2.size();
        vector<int> best;
        for (int i = max(0, k - n); i <= min(k, m); i++) {   // i digits from nums1, k-i from nums2
            vector<int> cand = merge(pick(nums1, i), pick(nums2, k - i));
            if (cand > best) best = cand;
        }
        return best;
    }
};
// ---- tests ----
vector<int> A, B;
map<tuple<int,int,int>, vector<int>> memo;
vector<int> brute(int i, int j, int r) {      // best sequence of r digits from A[i..], B[j..]
    if (r == 0) return {};
    auto key = make_tuple(i, j, r);
    if (memo.count(key)) return memo[key];
    vector<int> best; bool has = false;
    int rem = (int)A.size() - i + (int)B.size() - j;
    for (int p = i; p < (int)A.size(); p++) {
        if (rem - (p - i) - 1 < r - 1) break;
        int left = ((int)A.size() - p - 1) + ((int)B.size() - j);
        if (left < r - 1) continue;
        vector<int> c{A[p]}; auto t = brute(p + 1, j, r - 1); c.insert(c.end(), t.begin(), t.end());
        if (!has || c > best) { best = c; has = true; }
    }
    for (int q = j; q < (int)B.size(); q++) {
        int left = ((int)A.size() - i) + ((int)B.size() - q - 1);
        if (left < r - 1) continue;
        vector<int> c{B[q]}; auto t = brute(i, q + 1, r - 1); c.insert(c.end(), t.begin(), t.end());
        if (!has || c > best) { best = c; has = true; }
    }
    return memo[key] = best;
}
int main() {
    bool ok = true;
    { vector<int> a{3,4,6,5}, b{9,1,2,5,8,3}; ok &= Solution().maxNumber(a, b, 5) == vector<int>({9,8,6,5,3}); }
    { vector<int> a{6,7}, b{6,0,4}; ok &= Solution().maxNumber(a, b, 5) == vector<int>({6,7,6,0,4}); }
    { vector<int> a{3,9}, b{8,9}; ok &= Solution().maxNumber(a, b, 3) == vector<int>({9,8,9}); }
    if (!ok) { cout << "FAIL 321 examples\n"; return 0; }
    mt19937 rng(7);
    for (int it = 0; it < 500; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6; A.assign(m, 0); B.assign(n, 0);
        int lim = 1 + rng() % 10;
        for (auto &x : A) x = rng() % lim;
        for (auto &x : B) x = rng() % lim;
        int k = 1 + rng() % (m + n);
        memo.clear();
        vector<int> a = A, b = B;
        if (Solution().maxNumber(a, b, k) != brute(0, 0, k)) { cout << "FAIL 321 brute\n"; return 0; }
    }
    cout << "OK 321\n";
}
