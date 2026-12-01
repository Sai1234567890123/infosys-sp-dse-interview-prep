// LC 1535 Find the Winner of an Array Game
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int getWinner(vector<int>& arr, int k) {
        int cur = arr[0], wins = 0;
        // after one pass the maximum is at the front and never loses, so one pass is enough
        for (int i = 1; i < (int)arr.size(); i++) {
            if (arr[i] > cur) { cur = arr[i]; wins = 1; }   // new champion has won this round
            else wins++;
            if (wins == k) return cur;
        }
        return cur;                                         // the overall maximum
    }
};
// ---- tests ----
int brute(vector<int> a, int k) {
    deque<int> d(a.begin(), a.end()); int w = 0;
    k = min(k, (int)a.size() + 1);
    while (true) {
        int x = d[0], y = d[1]; d.pop_front(); d.pop_front();
        if (x > y) { d.push_front(x); d.push_back(y); w++; } else { d.push_front(y); d.push_back(x); w = 1; }
        if (w >= k) return d[0];
    }
}
int main() {
    bool ok = true;
    { vector<int> a{2,1,3,5,4,6,7}; ok &= Solution().getWinner(a, 2) == 5; }
    { vector<int> a{3,2,1}; ok &= Solution().getWinner(a, 10) == 3; }
    if (!ok) cout << "FAIL 1535 examples\n";
    mt19937 rng(1535);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 8; vector<int> a(n); iota(a.begin(), a.end(), 1); shuffle(a.begin(), a.end(), rng);
        int k = 1 + rng() % 12;
        if (Solution().getWinner(a, k) != brute(a, k)) { ok = false; cout << "FAIL 1535 brute\n"; }
    }
    cout << (ok ? "OK 1535" : "FAIL 1535") << "\n";
}
