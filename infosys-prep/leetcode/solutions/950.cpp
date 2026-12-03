// LC 950 Reveal Cards In Increasing Order
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> deckRevealedIncreasing(vector<int>& deck) {
        int n = deck.size();
        sort(deck.begin(), deck.end());
        deque<int> q;                         // positions in the order they get revealed
        for (int i = 0; i < n; i++) q.push_back(i);
        vector<int> res(n);
        for (int c : deck) {                  // smallest card goes to the next revealed position
            res[q.front()] = c;
            q.pop_front();
            if (!q.empty()) { q.push_back(q.front()); q.pop_front(); }   // next top moves to bottom
        }
        return res;
    }
};
// ---- tests ----
vector<int> reveal(vector<int> d) {   // simulate the process directly
    deque<int> q(d.begin(), d.end()); vector<int> out;
    while (!q.empty()) { out.push_back(q.front()); q.pop_front(); if (!q.empty()) { q.push_back(q.front()); q.pop_front(); } }
    return out;
}
int main() {
    bool ok = true;
    { vector<int> a{17,13,11,2,3,5,7}; if (Solution().deckRevealedIncreasing(a) != vector<int>{2,13,3,11,5,17,7}) { ok = false; cout << "FAIL 950 ex1\n"; } }
    { vector<int> a{1,1000}; if (Solution().deckRevealedIncreasing(a) != vector<int>{1,1000}) { ok = false; cout << "FAIL 950 ex2\n"; } }
    mt19937 rng(11);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 12 + 1; set<int> s; while ((int)s.size() < n) s.insert(rng() % 100 + 1);
        vector<int> a(s.begin(), s.end()); shuffle(a.begin(), a.end(), rng);
        vector<int> r = reveal(Solution().deckRevealedIncreasing(a));
        if (!is_sorted(r.begin(), r.end()) || (int)r.size() != n) { ok = false; cout << "FAIL 950 check\n"; break; }
    }
    if (ok) cout << "OK 950\n";
}
