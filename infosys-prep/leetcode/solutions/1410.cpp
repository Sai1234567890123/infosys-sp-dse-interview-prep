// LC 1410 HTML Entity Parser
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string entityParser(string text) {
        static const vector<pair<string, char>> ent = {
            {"&quot;", '"'}, {"&apos;", '\''}, {"&amp;", '&'},
            {"&gt;", '>'}, {"&lt;", '<'}, {"&frasl;", '/'}};
        string res;
        int n = text.size();
        for (int i = 0; i < n; ) {
            bool done = false;
            if (text[i] == '&')
                for (auto& [name, ch] : ent)
                    if (text.compare(i, name.size(), name) == 0) {   // entity starts here
                        res += ch; i += name.size(); done = true; break;
                    }
            if (!done) res += text[i++];   // single left-to-right pass: "&amp;gt;" -> "&gt;"
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().entityParser("&amp; is an HTML entity but &ambassador; is not.") == "& is an HTML entity but &ambassador; is not.";
    ok &= Solution().entityParser("and I quote: &quot;...&quot;") == "and I quote: \"...\"";
    ok &= Solution().entityParser("&amp;gt;") == "&gt;";
    // random: glue real entities and harmless pieces, build the expected answer alongside
    vector<pair<string, string>> real = {{"&quot;", "\""}, {"&apos;", "'"}, {"&amp;", "&"}, {"&gt;", ">"}, {"&lt;", "<"}, {"&frasl;", "/"}};
    vector<string> fake = {"&", "&x;", "&am", "&ambassador;", "&gt", "&&", "x", "y", " ", "q"};
    mt19937 rng(79);
    for (int it = 0; it < 500 && ok; it++) {
        string in, exp; int k = 1 + rng() % 8;
        for (int t = 0; t < k; t++) {
            if (rng() % 2) { auto& e = real[rng() % real.size()]; in += e.first; exp += e.second; }
            else { auto& f = fake[rng() % fake.size()]; in += f; exp += f; }
        }
        if (Solution().entityParser(in) != exp) { ok = false; cout << in << "\n"; }
    }
    cout << (ok ? "OK 1410" : "FAIL 1410") << "\n";
}
