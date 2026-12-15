// Zadanie 15: Słowo (etap I, 2023/2024)
// Liczba podziałów na >=2 kawałki z samogłoską w każdym (a,e,i,o,u,y).
#include <bits/stdc++.h>
using namespace std;

typedef unsigned __int128 U;  // wynik do 2^98

string napis(U x) {
    if (x == 0) return "0";
    string s;
    while (x) { s += char('0' + (int)(x % 10)); x /= 10; }
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    string s;
    cin >> s;
    int n = s.size();
    auto sam = [](char c) { return string("aeiouy").find(c) != string::npos; };
    vector<U> f(n + 1, 0);
    f[0] = 1;
    for (int i = 1; i <= n; i++)
        for (int j = i - 1; j >= 0; j--)
            if (any_of(s.begin() + j, s.begin() + i, sam)) f[i] += f[j];
    cout << napis(f[n] - 1) << "\n";  // minus podział na jeden kawałek
    return 0;
}
