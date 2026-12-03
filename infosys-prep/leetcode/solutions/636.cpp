// LC 636 Exclusive Time of Functions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> exclusiveTime(int n, vector<string>& logs) {
        vector<int> res(n, 0), st;   // st = call stack of function ids
        int prev = 0;                // first time unit not yet credited to anyone
        for (auto& lg : logs) {
            int p1 = lg.find(':'), p2 = lg.rfind(':');
            int id = stoi(lg.substr(0, p1));
            bool start = lg[p1 + 1] == 's';
            int t = stoi(lg.substr(p2 + 1));
            if (start) {
                if (!st.empty()) res[st.back()] += t - prev;   // running function worked until t-1
                st.push_back(id);
                prev = t;                                      // start = beginning of unit t
            } else {
                res[st.back()] += t - prev + 1;                // end = end of unit t, so +1
                st.pop_back();
                prev = t + 1;                                  // caller resumes at t+1
            }
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<string> l{"0:start:0","1:start:2","1:end:5","0:end:6"}; ok &= Solution().exclusiveTime(2, l) == vector<int>{3,4}; }
    { vector<string> l{"0:start:0","0:start:2","0:end:5","0:start:6","0:end:6","0:end:7"}; ok &= Solution().exclusiveTime(1, l) == vector<int>{8}; }
    { vector<string> l{"0:start:0","0:start:2","0:end:5","1:start:6","1:end:6","0:end:7"}; ok &= Solution().exclusiveTime(2, l) == vector<int>{7,1}; }
    if (!ok) { cout << "FAIL 636 examples\n"; return 0; }
    mt19937 rng(41);
    for (int it = 0; it < 500; it++) {
        // random valid trace: credit each time unit to the top of the stack
        int n = 1 + rng() % 3, cur = 0; vector<int> st, want(n, 0); vector<string> logs; char last = 'e';
        int calls = 0, maxCalls = 1 + rng() % 5;
        auto run = [&](int k) { for (int u = 0; u < k; u++) { if (!st.empty()) want[st.back()]++; cur++; } };
        while (true) {
            bool canStart = calls < maxCalls, canEnd = !st.empty();
            if (!canStart && !canEnd) break;
            bool doStart = canStart && (!canEnd || rng() % 2);
            int minRun = (last == 's') ? 1 : (doStart ? 0 : 1);   // start->start/end and end->end need >=1 unit
            run(minRun + rng() % 3);
            if (doStart) { int id = rng() % n; logs.push_back(to_string(id) + ":start:" + to_string(cur)); st.push_back(id); calls++; last = 's'; }
            else { logs.push_back(to_string(st.back()) + ":end:" + to_string(cur - 1)); st.pop_back(); last = 'e'; }
        }
        if (Solution().exclusiveTime(n, logs) != want) { ok = false; break; }
    }
    cout << (ok ? "OK 636" : "FAIL 636 brute") << "\n";
}
