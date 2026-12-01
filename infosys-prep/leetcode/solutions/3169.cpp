// LC 3169 Count Days Without Meetings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countDays(int days, vector<vector<int>>& meetings) {
        sort(meetings.begin(), meetings.end());      // by start day
        int free = 0, lastEnd = 0;                   // last day covered so far
        for (auto& m : meetings) {
            if (m[0] > lastEnd + 1) free += m[0] - lastEnd - 1;   // gap before this meeting
            lastEnd = max(lastEnd, m[1]);
        }
        free += days - lastEnd;                      // days after the last meeting
        return free;
    }
};
// ---- tests ----
int brute(int days, vector<vector<int>> m) {
    vector<bool> busy(days + 1); for (auto& x : m) for (int d = x[0]; d <= x[1]; d++) busy[d] = true;
    int c = 0; for (int d = 1; d <= days; d++) c += !busy[d]; return c;
}
int main() {
    bool ok = true;
    { vector<vector<int>> m{{5,7},{1,3},{9,10}}; ok &= Solution().countDays(10, m) == 2; }
    { vector<vector<int>> m{{2,4},{1,3}}; ok &= Solution().countDays(5, m) == 1; }
    { vector<vector<int>> m{{1,6}}; ok &= Solution().countDays(6, m) == 0; }
    mt19937 rng(101);
    for (int it = 0; it < 400 && ok; it++) {
        int days = 1 + rng() % 20, n = 1 + rng() % 5; vector<vector<int>> m(n);
        for (auto& x : m) { int a = 1 + rng() % days, b = 1 + rng() % days; x = {min(a, b), max(a, b)}; }
        int b = brute(days, m);
        if (Solution().countDays(days, m) != b) ok = false;
    }
    cout << (ok ? "OK 3169" : "FAIL 3169") << "\n";
}
