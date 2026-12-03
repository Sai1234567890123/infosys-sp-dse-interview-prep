// LC 287 Find the Duplicate Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        // View i -> nums[i] as a linked list starting at index 0. Values are in [1, n], so the walk
        // never returns to 0 and must enter a cycle; the cycle entrance is the value with two incoming edges.
        int slow = nums[0], fast = nums[nums[0]];
        while (slow != fast) {                   // phase 1: tortoise and hare meet inside the cycle
            slow = nums[slow];
            fast = nums[nums[fast]];
        }
        slow = 0;                                 // phase 2: restart one pointer from the head
        while (slow != fast) {                    // both move one step; they meet at the cycle entrance
            slow = nums[slow];
            fast = nums[fast];
        }
        return slow;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto check = [&](vector<int> a, int exp, const char* name) {
        int r = Solution().findDuplicate(a); if (r != exp) { ok = false; cout << name << " got " << r << "\n"; }
    };
    check({1,3,4,2,2}, 2, "ex1");
    check({3,1,3,4,2}, 3, "ex2");
    check({3,3,3,3,3}, 3, "ex3");
    mt19937 rng(287);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10, d = 1 + rng() % n;
        // a valid input: some distinct values once, and d appearing 2+ times, total n+1 entries
        vector<int> others; for (int v = 1; v <= n; v++) if (v != d) others.push_back(v);
        shuffle(others.begin(), others.end(), rng);
        int keep = rng() % (others.size() + 1);
        if (keep > n - 1) keep = n - 1;
        vector<int> a(others.begin(), others.begin() + keep);
        while ((int)a.size() < n + 1) a.push_back(d);
        shuffle(a.begin(), a.end(), rng);
        check(a, d, "brute");
    }
    cout << (ok ? "OK 287" : "FAIL 287") << "\n";
}
