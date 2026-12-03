// LC 2058 Find the Minimum and Maximum Number of Nodes Between Critical Points
#include <bits/stdc++.h>
using namespace std;
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};
class Solution {
public:
    vector<int> nodesBetweenCriticalPoints(ListNode* head) {
        int first = -1, last = -1, minD = INT_MAX;
        int pos = 1;                                  // position of cur
        ListNode* prev = head;
        for (ListNode* cur = head->next; cur && cur->next; prev = cur, cur = cur->next, pos++) {
            int a = prev->val, b = cur->val, c = cur->next->val;
            if ((b > a && b > c) || (b < a && b < c)) {
                if (first == -1) first = pos;
                else minD = min(minD, pos - last);    // closest pair is always adjacent
                last = pos;
            }
        }
        if (first == last) return {-1, -1};           // fewer than two critical points
        return {minD, last - first};
    }
};
// ---- tests ----
ListNode* build(const vector<int>& v) {
    ListNode* h = nullptr;
    for (int i = (int)v.size() - 1; i >= 0; i--) h = new ListNode(v[i], h);
    return h;
}
int main() {
    bool good = true;
    auto check = [&](vector<int> v, vector<int> exp) {
        auto got = Solution().nodesBetweenCriticalPoints(build(v));
        if (got != exp) { good = false; printf("FAIL 2058 got [%d,%d]\n", got[0], got[1]); }
    };
    check({3,1}, {-1,-1});
    check({5,3,1,2,5,1,2}, {1,3});
    check({1,3,2,2,3,2,2,2,7}, {3,3});
    if (good) puts("OK 2058");
}
