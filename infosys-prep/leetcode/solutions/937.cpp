// LC 937 Reorder Data in Log Files
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> reorderLogFiles(vector<string>& logs) {
        vector<pair<string, string>> letters;           // (content, identifier)
        vector<string> digits;
        for (auto &l : logs) {
            size_t sp = l.find(' ');
            string id = l.substr(0, sp), content = l.substr(sp + 1);
            if (isdigit(content[0])) digits.push_back(l);   // digit-logs keep their order
            else letters.push_back({content, id});
        }
        sort(letters.begin(), letters.end());           // by content, then identifier
        vector<string> res;
        for (auto &[c, id] : letters) res.push_back(id + " " + c);
        res.insert(res.end(), digits.begin(), digits.end());
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<string> l{"dig1 8 1 5 1","let1 art can","dig2 3 6","let2 own kit dig","let3 art zero"};
      ok &= Solution().reorderLogFiles(l) == vector<string>{"let1 art can","let3 art zero","let2 own kit dig","dig1 8 1 5 1","dig2 3 6"}; }
    { vector<string> l{"a1 9 2 3 1","g1 act car","zo4 4 7","ab1 off key dog","a8 act zoo"};
      ok &= Solution().reorderLogFiles(l) == vector<string>{"g1 act car","a8 act zoo","ab1 off key dog","a1 9 2 3 1","zo4 4 7"}; }
    cout << (ok ? "OK 937" : "FAIL 937") << endl;
}
