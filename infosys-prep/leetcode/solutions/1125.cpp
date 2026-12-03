// LC 1125 Smallest Sufficient Team
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> smallestSufficientTeam(vector<string>& req_skills, vector<vector<string>>& people) {
        int s = req_skills.size(), p = people.size(), full = (1 << s) - 1;
        unordered_map<string, int> id;
        for (int i = 0; i < s; i++) id[req_skills[i]] = i;
        vector<int> skill(p, 0);                     // skill bitmask of each person
        for (int i = 0; i < p; i++)
            for (auto& sk : people[i]) skill[i] |= 1 << id[sk];
        // dp[mask] = fewest people whose combined skills are exactly mask; remember how we got there
        vector<int> dp(1 << s, INT_MAX), prevMask(1 << s, -1), person(1 << s, -1);
        dp[0] = 0;
        for (int mask = 0; mask <= full; mask++) {   // adding people only grows the mask, so this order works
            if (dp[mask] == INT_MAX) continue;
            for (int i = 0; i < p; i++) {
                int nm = mask | skill[i];
                if (nm != mask && dp[mask] + 1 < dp[nm]) {
                    dp[nm] = dp[mask] + 1; prevMask[nm] = mask; person[nm] = i;
                }
            }
        }
        vector<int> team;
        for (int m = full; m != 0; m = prevMask[m]) team.push_back(person[m]);  // walk back
        return team;
    }
};
// ---- tests ----
int bruteSize(int s, vector<int>& skill) {
    int p = skill.size(), best = INT_MAX;
    for (int sub = 0; sub < (1 << p); sub++) {
        int m = 0;
        for (int i = 0; i < p; i++) if (sub >> i & 1) m |= skill[i];
        if (m == (1 << s) - 1) best = min(best, __builtin_popcount(sub));
    }
    return best;
}
int main() {
    bool good = true;
    auto check = [&](vector<string> req, vector<vector<string>> people, int expSize) {
        auto got = Solution().smallestSufficientTeam(req, people);
        set<string> cov; set<int> uniq(got.begin(), got.end());
        for (int i : got) for (auto& sk : people[i]) cov.insert(sk);
        if ((int)got.size() != expSize || uniq.size() != got.size() || cov.size() != req.size()) {
            good = false; printf("FAIL 1125 size %d exp %d\n", (int)got.size(), expSize);
        }
    };
    check({"java","nodejs","reactjs"}, {{"java"},{"nodejs"},{"nodejs","reactjs"}}, 2);
    check({"algorithms","math","java","reactjs","csharp","aws"},
          {{"algorithms","math","java"},{"algorithms","math","reactjs"},{"java","csharp","aws"},{"reactjs","csharp"},{"csharp","math"},{"aws","java"}}, 2);
    mt19937 rng(48);
    for (int t = 0; t < 300 && good; t++) {
        int s = 1 + rng() % 6, p = 1 + rng() % 8;
        vector<string> req;
        for (int i = 0; i < s; i++) req.push_back(string(1, 'a' + i));
        vector<vector<string>> people(p);
        vector<int> skill(p, 0);
        for (int i = 0; i < p; i++) for (int j = 0; j < s; j++) if (rng() % 3 == 0) { people[i].push_back(req[j]); skill[i] |= 1 << j; }
        int all = 0; for (int x : skill) all |= x;
        if (all != (1 << s) - 1) { people[0].clear(); skill[0] = (1 << s) - 1; for (auto& r : req) people[0].push_back(r); }
        check(req, people, bruteSize(s, skill));
    }
    if (good) puts("OK 1125");
}
