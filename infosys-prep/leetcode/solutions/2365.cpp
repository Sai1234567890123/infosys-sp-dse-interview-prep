// LC 2365 Task Scheduler II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long taskSchedulerII(vector<int>& tasks, int space) {
        unordered_map<int, long long> last;      // task type -> day it was last done
        long long day = 0;
        for (int t : tasks) {
            day++;                               // earliest is the next day
            auto it = last.find(t);
            if (it != last.end()) day = max(day, it->second + space + 1);  // wait out the cooldown
            last[t] = day;
        }
        return day;
    }
};
// ---- tests ----
long long brute(vector<int>& tasks, int space) {
    map<int, long long> last; long long day = 0; size_t i = 0;
    while (i < tasks.size()) { day++; auto it = last.find(tasks[i]); if (it == last.end() || day - it->second > space) { last[tasks[i]] = day; i++; } }
    return day;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,1,2,3,1}; ok &= Solution().taskSchedulerII(a,3) == 9; }
    { vector<int> a{5,8,8,5}; ok &= Solution().taskSchedulerII(a,2) == 6; }
    mt19937 rng(27);
    for (int t = 0; t < 300 && ok; t++) { int n = 1 + rng() % 10, s = 1 + rng() % n; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 3; ok &= Solution().taskSchedulerII(a,s) == brute(a,s); }
    puts(ok ? "OK 2365" : "FAIL 2365");
}
