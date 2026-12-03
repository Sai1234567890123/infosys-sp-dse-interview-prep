// LC 388 Longest Absolute File Path
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int lengthLongestPath(string input) {
        vector<int> pathLen{0};                      // pathLen[d] = length of "a/b/.../" up to depth d
        int best = 0, i = 0, n = input.size();
        while (i < n) {
            int depth = 0;
            while (i < n && input[i] == '\t') { depth++; i++; }   // number of tabs = depth
            int start = i; bool isFile = false;
            while (i < n && input[i] != '\n') { if (input[i] == '.') isFile = true; i++; }
            int len = i - start;
            pathLen.resize(depth + 1);               // drop deeper entries: we left those folders
            if (isFile) best = max(best, pathLen[depth] + len);
            else pathLen.push_back(pathLen[depth] + len + 1);     // +1 for the '/'
            i++;                                     // skip '\n'
        }
        return best;
    }
};
// ---- tests ----
mt19937 rng(79);
struct Node { string name; bool file; vector<Node> kids; };
string rname(bool file) { string s; int L = 1 + rng() % 4; for (int i = 0; i < L; i++) s += "ab c"[rng() % 4]; if (s[0] == ' ') s[0] = 'x'; if (file) s += ".e"; return s; }
Node genNode(int depth) {
    Node x; x.file = depth == 0 || rng() % 3 == 0; x.name = rname(x.file);
    if (!x.file) { int k = rng() % 4; for (int i = 0; i < k; i++) x.kids.push_back(genNode(depth - 1)); }
    return x;
}
void serialize(const Node& x, int d, vector<string>& lines) { lines.push_back(string(d, '\t') + x.name); for (auto& k : x.kids) serialize(k, d + 1, lines); }
int longest(const Node& x, int prefix) {
    if (x.file) return prefix + (int)x.name.size();
    int b = 0; for (auto& k : x.kids) b = max(b, longest(k, prefix + (int)x.name.size() + 1));
    return b;
}
int main() {
    bool ok = true;
    ok &= Solution().lengthLongestPath("dir\n\tsubdir1\n\tsubdir2\n\t\tfile.ext") == 20;
    ok &= Solution().lengthLongestPath("dir\n\tsubdir1\n\t\tfile1.ext\n\t\tsubsubdir1\n\tsubdir2\n\t\tsubsubdir2\n\t\t\tfile2.ext") == 32;
    ok &= Solution().lengthLongestPath("a") == 0;
    if (!ok) { cout << "FAIL 388 examples\n"; return 0; }
    for (int it = 0; it < 400; it++) {
        int roots = 1 + rng() % 3; vector<string> lines; int exp = 0;
        for (int r = 0; r < roots; r++) { Node x = genNode(4); serialize(x, 0, lines); exp = max(exp, longest(x, 0)); }
        string s; for (size_t i = 0; i < lines.size(); i++) { if (i) s += "\n"; s += lines[i]; }
        if (Solution().lengthLongestPath(s) != exp) { cout << "FAIL 388 brute\n"; return 0; }
    }
    cout << "OK 388\n";
}
