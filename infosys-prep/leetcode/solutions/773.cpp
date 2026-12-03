// LC 773 Sliding Puzzle
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int slidingPuzzle(vector<vector<int>>& board) {
        string start;
        for (auto &row : board) for (int x : row) start += char('0' + x);
        const string target = "123450";
        // neighbours of each index in the flattened 2x3 board
        vector<vector<int>> adj{{1, 3}, {0, 2, 4}, {1, 5}, {0, 4}, {1, 3, 5}, {2, 4}};
        unordered_map<string, int> dist{{start, 0}};
        queue<string> q; q.push(start);
        while (!q.empty()) {                         // BFS over the 720 board states
            string s = q.front(); q.pop();
            if (s == target) return dist[s];
            int z = s.find('0');
            for (int nb : adj[z]) {
                string t = s; swap(t[z], t[nb]);     // slide a tile into the hole
                if (!dist.count(t)) { dist[t] = dist[s] + 1; q.push(t); }
            }
        }
        return -1;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> b{{1,2,3},{4,0,5}}; ok &= Solution().slidingPuzzle(b) == 1; }
    { vector<vector<int>> b{{1,2,3},{5,4,0}}; ok &= Solution().slidingPuzzle(b) == -1; }
    { vector<vector<int>> b{{4,1,2},{5,0,3}}; ok &= Solution().slidingPuzzle(b) == 5; }
    if (!ok) { cout << "FAIL 773 examples\n"; return 0; }
    // brute check: one BFS backwards from the solved state gives the answer for all 720 boards
    vector<vector<int>> adj{{1, 3}, {0, 2, 4}, {1, 5}, {0, 4}, {1, 3, 5}, {2, 4}};
    map<string, int> d{{"123450", 0}}; queue<string> q; q.push("123450");
    while (!q.empty()) { string s = q.front(); q.pop(); int z = s.find('0');
        for (int nb : adj[z]) { string t = s; swap(t[z], t[nb]); if (!d.count(t)) { d[t] = d[s] + 1; q.push(t); } } }
    string p = "012345";
    do {
        vector<vector<int>> b{{p[0]-'0',p[1]-'0',p[2]-'0'},{p[3]-'0',p[4]-'0',p[5]-'0'}};
        int exp = d.count(p) ? d[p] : -1;
        if (Solution().slidingPuzzle(b) != exp) { cout << "FAIL 773 brute\n"; return 0; }
    } while (next_permutation(p.begin(), p.end()));
    cout << "OK 773\n";
}
