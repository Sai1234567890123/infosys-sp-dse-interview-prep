// LC 1169 Invalid Transactions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> invalidTransactions(vector<string>& transactions) {
        int n = transactions.size();
        vector<string> name(n), city(n);
        vector<int> tm(n), amt(n);
        for (int i = 0; i < n; i++) {                   // parse "name,time,amount,city"
            stringstream ss(transactions[i]); string a, b, c, d;
            getline(ss, a, ','); getline(ss, b, ','); getline(ss, c, ','); getline(ss, d, ',');
            name[i] = a; tm[i] = stoi(b); amt[i] = stoi(c); city[i] = d;
        }
        vector<string> res;
        for (int i = 0; i < n; i++) {
            bool bad = amt[i] > 1000;                   // rule 1: amount over 1000
            for (int j = 0; j < n && !bad; j++)         // rule 2: same name, other city, within 60 minutes
                if (name[i] == name[j] && city[i] != city[j] && abs(tm[i] - tm[j]) <= 60) bad = true;
            if (bad) res.push_back(transactions[i]);
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto run = [](vector<string> t) { auto r = Solution().invalidTransactions(t); sort(r.begin(), r.end()); return r; };
    ok &= run({"alice,20,800,mtv","alice,50,100,beijing"}) == vector<string>{"alice,20,800,mtv","alice,50,100,beijing"};
    ok &= run({"alice,20,800,mtv","alice,50,1200,mtv"}) == vector<string>{"alice,50,1200,mtv"};
    ok &= run({"alice,20,800,mtv","bob,50,1200,mtv"}) == vector<string>{"bob,50,1200,mtv"};
    cout << (ok ? "OK 1169" : "FAIL 1169") << endl;
}
