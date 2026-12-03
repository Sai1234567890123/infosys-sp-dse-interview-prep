// LC 2326 Spiral Matrix IV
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
    vector<vector<int>> spiralMatrix(int m, int n, ListNode* head) {
        vector<vector<int>> a(m, vector<int>(n, -1));   // unfilled cells stay -1
        int dr[4] = {0, 1, 0, -1}, dc[4] = {1, 0, -1, 0};   // right, down, left, up
        int r = 0, c = 0, d = 0;
        for (ListNode* p = head; p; p = p->next) {
            a[r][c] = p->val;
            int nr = r + dr[d], nc = c + dc[d];
            // turn clockwise when leaving the grid or hitting a filled cell
            if (nr < 0 || nr >= m || nc < 0 || nc >= n || a[nr][nc] != -1) {
                d = (d + 1) % 4; nr = r + dr[d]; nc = c + dc[d];
            }
            r = nr; c = nc;
        }
        return a;
    }
};
// ---- tests ----
ListNode* build(vector<int> v) { ListNode* h = nullptr; for (int i = (int)v.size() - 1; i >= 0; i--) h = new ListNode(v[i], h); return h; }
int main() {
    bool ok = true;
    ok &= Solution().spiralMatrix(3, 5, build({3,0,2,6,8,1,7,9,4,2,5,5,0})) == vector<vector<int>>({{3,0,2,6,8},{5,0,-1,-1,1},{5,2,4,9,7}});
    ok &= Solution().spiralMatrix(1, 4, build({0,1,2})) == vector<vector<int>>({{0,1,2,-1}});
    cout << (ok ? "OK 2326" : "FAIL 2326") << "\n";
}
