// LC 3175 Find The First Player to win K Games in a Row
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findWinningPlayer(vector<int>& skills, int k) {
        int n = skills.size(), cur = 0, wins = 0;      // cur = index of the player at the front
        for (int i = 1; i < n; i++) {
            if (skills[i] > skills[cur]) { cur = i; wins = 1; }  // challenger wins its first game
            else wins++;
            if (wins == k) return cur;
        }
        return cur;   // the strongest player reaches the front and then wins forever
    }
};
// ---- tests ----
int brute(vector<int>& s, int k) {
    deque<int> d; for (int i = 0; i < (int)s.size(); i++) d.push_back(i);
    int w = 0, last = -1; k = min(k, (int)s.size() + 1);
    while (true) {
        int a = d[0], b = d[1]; d.pop_front(); d.pop_front();
        int win = s[a] > s[b] ? a : b, lose = a + b - win;
        d.push_front(win); d.push_back(lose);
        w = (win == last) ? w + 1 : 1; last = win;
        if (w >= k) return win;
    }
}
int main() {
    bool ok = true;
    { vector<int> s{4,2,6,3,9}; ok &= Solution().findWinningPlayer(s, 2) == 2; }
    { vector<int> s{2,5,4}; ok &= Solution().findWinningPlayer(s, 3) == 1; }
    if (!ok) cout << "FAIL 3175 examples\n";
    mt19937 rng(3175);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 8; vector<int> s(n); iota(s.begin(), s.end(), 1); shuffle(s.begin(), s.end(), rng);
        int k = 1 + rng() % 12;
        if (Solution().findWinningPlayer(s, k) != brute(s, k)) { ok = false; cout << "FAIL 3175 brute\n"; }
    }
    cout << (ok ? "OK 3175" : "FAIL 3175") << "\n";
}
