// LC 470 Implement Rand10() Using Rand7()
#include <bits/stdc++.h>
using namespace std;
int rand7();   // provided by LeetCode
class Solution {
public:
    int rand10() {
        while (true) {
            // two rolls give a uniform number in 1..49
            int v = (rand7() - 1) * 7 + rand7();
            if (v <= 40) return (v - 1) % 10 + 1;   // 1..40 splits evenly into 10 groups of 4
            // 41..49 rejected: roll again (expected 49/40 rounds, about 2.45 calls)
        }
    }
};
// ---- tests ----
mt19937 rng7(28);
deque<int> scripted;   // when non-empty, rand7 returns these values in order
int rand7() { if (!scripted.empty()) { int v = scripted.front(); scripted.pop_front(); return v; } return rng7() % 7 + 1; }
int main() {
    bool ok = true;
    // exact check: over all 49 first-round outcomes, accepted ones hit each digit exactly 4 times
    vector<int> hits(11, 0);
    for (int a = 1; a <= 7; a++) for (int b = 1; b <= 7; b++) {
        if ((a - 1) * 7 + b > 40) continue;
        scripted = {a, b}; int r = Solution().rand10(); if (r < 1 || r > 10) ok = false; hits[r]++;
    }
    for (int d = 1; d <= 10; d++) if (hits[d] != 4) ok = false;
    // statistical check: 200000 calls, every value within 3% of the expected 20000
    vector<int> cnt(11, 0); Solution s;
    for (int i = 0; i < 200000; i++) { int r = s.rand10(); if (r < 1 || r > 10) { ok = false; break; } cnt[r]++; }
    for (int d = 1; d <= 10; d++) if (abs(cnt[d] - 20000) > 600) ok = false;
    puts(ok ? "OK 470" : "FAIL 470");
}
