// Zadanie 56: Największy substring (etap III, 2020/2021)
// Bierzemy znaki, które są >= wszystkich znaków na prawo (przejście od końca).
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s, w; cin >> s;
    char najw = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--)
        if (s[i] >= najw) { w += s[i]; najw = s[i]; }
    reverse(w.begin(), w.end());
    cout << w << "\n";
}
