// LC 3433 Count Mentions Per User
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> countMentions(int numberOfUsers, vector<vector<string>>& events) {
        // Process by time; at equal times OFFLINE goes before MESSAGE.
        sort(events.begin(), events.end(), [](const vector<string>& a, const vector<string>& b) {
            int ta = stoi(a[1]), tb = stoi(b[1]);
            if (ta != tb) return ta < tb;
            return a[0] == "OFFLINE" && b[0] != "OFFLINE";
        });
        vector<int> mentions(numberOfUsers, 0), backOnline(numberOfUsers, 0); // online when time >= backOnline
        for (auto& e : events) {
            int t = stoi(e[1]);
            if (e[0] == "OFFLINE") { backOnline[stoi(e[2])] = t + 60; continue; }
            if (e[2] == "ALL") { for (int& m : mentions) m++; }
            else if (e[2] == "HERE") { for (int u = 0; u < numberOfUsers; u++) if (backOnline[u] <= t) mentions[u]++; }
            else {
                stringstream ss(e[2]); string tok;
                while (ss >> tok) mentions[stoi(tok.substr(2))]++; // "id7" -> 7; repeats count again
            }
        }
        return mentions;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<string>> e1 = {{"MESSAGE","10","id1 id0"},{"OFFLINE","11","0"},{"MESSAGE","71","HERE"}};
    vector<vector<string>> e2 = {{"MESSAGE","10","id1 id0"},{"OFFLINE","11","0"},{"MESSAGE","12","ALL"}};
    vector<vector<string>> e3 = {{"OFFLINE","10","0"},{"MESSAGE","12","HERE"}};
    vector<vector<string>> e4 = {{"MESSAGE","5","HERE"},{"OFFLINE","5","1"},{"MESSAGE","5","id1 id1"}}; // own: same-time ordering
    if (Solution().countMentions(2, e1) != vector<int>{2,2}) { ok = false; cout << "FAIL 3433 ex1\n"; }
    if (Solution().countMentions(2, e2) != vector<int>{2,2}) { ok = false; cout << "FAIL 3433 ex2\n"; }
    if (Solution().countMentions(2, e3) != vector<int>{0,1}) { ok = false; cout << "FAIL 3433 ex3\n"; }
    if (Solution().countMentions(2, e4) != vector<int>{1,2}) { ok = false; cout << "FAIL 3433 own\n"; }
    if (ok) cout << "OK 3433\n";
}
