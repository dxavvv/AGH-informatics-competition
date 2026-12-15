// Zadanie 64: Dekompresja (etap III, 2018/2019)
// [DX] = D powtórzeń X, z zagnieżdżeniami; rekurencyjny parser.
#include <bits/stdc++.h>
using namespace std;

string s;
size_t poz = 0;

string sekwencja() {
    string w;
    while (poz < s.size() && s[poz] != ']') {
        if (s[poz] == '[') {
            poz++;
            int d = s[poz++] - '0';
            string x = sekwencja();
            poz++;  // ']'
            for (int i = 0; i < d; i++) w += x;
        } else w += s[poz++];
    }
    return w;
}

int main() {
    cin >> s;
    cout << sekwencja() << "\n";
}
