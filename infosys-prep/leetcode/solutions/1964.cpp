// LC 1964 Find the Longest Valid Obstacle Course at Each Position
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> longestObstacleCourseAtEachPosition(vector<int>& obstacles) {
        vector<int> tails;           // tails[L-1] = smallest last height of a non-decreasing course of length L
        vector<int> ans;
        for (int h : obstacles) {
            // upper_bound: equal heights may extend a course (non-decreasing)
            int pos = upper_bound(tails.begin(), tails.end(), h) - tails.begin();
            if (pos == (int)tails.size()) tails.push_back(h);
            else tails[pos] = h;
            ans.push_back(pos + 1);  // course ending at this obstacle has length pos+1
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<int> a) {
    int n = a.size(); vector<int> d(n, 1);
    for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) if (a[j] <= a[i]) d[i] = max(d[i], d[j] + 1);
    return d;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,2}; ok &= Solution().longestObstacleCourseAtEachPosition(a) == vector<int>({1,2,3,3}); }
    { vector<int> a{2,2,1}; ok &= Solution().longestObstacleCourseAtEachPosition(a) == vector<int>({1,2,1}); }
    { vector<int> a{3,1,5,6,4,2}; ok &= Solution().longestObstacleCourseAtEachPosition(a) == vector<int>({1,1,2,3,2,2}); }
    if (!ok) cout << "FAIL 1964 examples\n";
    mt19937 rng(1964);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 15; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 6;
        if (Solution().longestObstacleCourseAtEachPosition(a) != brute(a)) { ok = false; cout << "FAIL 1964 brute\n"; }
    }
    cout << (ok ? "OK 1964" : "FAIL 1964") << "\n";
}
