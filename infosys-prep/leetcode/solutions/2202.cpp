// LC 2202 Maximize the Topmost Element After K Moves
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumTop(vector<int>& nums, int k) {
        int n = nums.size();
        if (k == 0) return nums[0];
        if (n == 1) return (k % 2 == 1) ? -1 : nums[0];   // pop/push alternates; odd k leaves it empty
        int best = -1;
        // pop k-1 elements, then push back the largest of them
        for (int i = 0; i < min(k - 1, n); i++) best = max(best, nums[i]);
        // or pop exactly k and expose nums[k]
        if (k < n) best = max(best, nums[k]);
        return best;
    }
};
// ---- tests ----
int brute(vector<int> pile, vector<int> hand, int k) {   // try every sequence of moves
    if (k == 0) return pile.empty() ? -1 : pile[0];
    int b = -1;
    if (!pile.empty()) { vector<int> p(pile.begin() + 1, pile.end()), h = hand; h.push_back(pile[0]); b = max(b, brute(p, h, k - 1)); }
    for (size_t i = 0; i < hand.size(); i++) { vector<int> p = pile, h = hand; p.insert(p.begin(), h[i]); h.erase(h.begin() + i); b = max(b, brute(p, h, k - 1)); }
    return b;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int k, int exp) { int r = Solution().maximumTop(v, k); if (r != exp) { ok = false; printf("FAIL 2202 got %d exp %d\n", r, exp); } };
    chk({5,2,2,4,0,6}, 4, 5); chk({2}, 1, -1);
    mt19937 rng(15);
    for (int t = 0; t < 300; t++) { int n = rng() % 4 + 1, k = rng() % 7; vector<int> v(n); for (auto& x : v) x = rng() % 10; chk(v, k, brute(v, {}, k)); }
    if (ok) puts("OK 2202");
}
