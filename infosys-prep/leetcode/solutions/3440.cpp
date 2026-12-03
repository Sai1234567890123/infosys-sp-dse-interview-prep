// LC 3440 Reschedule Meetings for Maximum Free Time II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxFreeTime(int eventTime, vector<int>& startTime, vector<int>& endTime) {
        int n = startTime.size();
        // gap[j] = free time before meeting j (gap[n] = after the last meeting)
        vector<int> gap(n + 1);
        gap[0] = startTime[0];
        for (int j = 1; j < n; j++) gap[j] = startTime[j] - endTime[j - 1];
        gap[n] = eventTime - endTime[n - 1];
        // preMax[j] = max of gap[0..j-1], sufMax[j] = max of gap[j..n]
        vector<int> preMax(n + 2, 0), sufMax(n + 2, 0);
        for (int j = 0; j <= n; j++) preMax[j + 1] = max(preMax[j], gap[j]);
        for (int j = n; j >= 0; j--) sufMax[j] = max(sufMax[j + 1], gap[j]);
        int best = 0;
        for (int i = 0; i < n; i++) {                // try moving meeting i (between gap[i] and gap[i+1])
            int dur = endTime[i] - startTime[i];
            int merged = gap[i] + gap[i + 1];        // slide it to one side: the two gaps join
            // a gap not touching meeting i that can hold it lets us remove it completely
            if (max(preMax[i], sufMax[i + 2]) >= dur) merged += dur;
            best = max(best, merged);
        }
        return best;
    }
};
// ---- tests ----
int longestFree(int T, const vector<pair<int,int>>& m) {
    vector<int> busy(T, 0); for (auto [s, e] : m) for (int t = s; t < e; t++) busy[t] = 1;
    int best = 0, run = 0; for (int t = 0; t < T; t++) { run = busy[t] ? 0 : run + 1; best = max(best, run); }
    return best;
}
int brute(int T, const vector<int>& st, const vector<int>& en) {
    int n = st.size(); vector<pair<int,int>> m; for (int i = 0; i < n; i++) m.push_back({st[i], en[i]});
    int best = longestFree(T, m);
    for (int i = 0; i < n; i++) {
        int dur = en[i] - st[i];
        for (int s = 0; s + dur <= T; s++) {
            bool clash = false;
            for (int j = 0; j < n; j++) if (j != i && s < en[j] && st[j] < s + dur) clash = true;
            if (clash) continue;
            auto mm = m; mm[i] = {s, s + dur}; best = max(best, longestFree(T, mm));
        }
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> s{1,3}, e{2,5}; ok &= Solution().maxFreeTime(5, s, e) == 2; }
    { vector<int> s{0,7,9}, e{1,8,10}; ok &= Solution().maxFreeTime(10, s, e) == 7; }
    { vector<int> s{0,3,7,9}, e{1,4,8,10}; ok &= Solution().maxFreeTime(10, s, e) == 6; }
    { vector<int> s{0,1,2,3,4}, e{1,2,3,4,5}; ok &= Solution().maxFreeTime(5, s, e) == 0; }
    mt19937 rng(167);
    for (int it = 0; it < 500 && ok; it++) {
        int T = 2 + rng() % 18;
        vector<int> cuts; for (int t = 0; t <= T; t++) if (rng() % 2) cuts.push_back(t);   // sorted points
        vector<int> s, e;
        for (size_t j = 0; j + 1 < cuts.size(); j += 2) if (rng() % 3) { s.push_back(cuts[j]); e.push_back(cuts[j + 1]); }
        if (s.size() < 2) continue;
        if (Solution().maxFreeTime(T, s, e) != brute(T, s, e)) ok = false;
    }
    cout << (ok ? "OK 3440" : "FAIL 3440") << "\n";
}
