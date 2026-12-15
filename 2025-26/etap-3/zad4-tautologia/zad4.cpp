// Zadanie 39: Tautologia (etap III, 2025/2026)
// Parser rekurencyjny (priorytety: ! > & > ^ > |); sprawdzamy wszystkie
// wartościowania pierwszych k liter A...
#include <bits/stdc++.h>
using namespace std;

string s;
size_t poz;
int maska;

bool alt();
bool neg() {
    char c = s[poz];
    if (c == '!') { poz++; return !neg(); }
    if (c == '(') { poz++; bool w = alt(); poz++; return w; }
    poz++;
    return (maska >> (c - 'A')) & 1;
}
bool kon() { bool w = neg(); while (poz < s.size() && s[poz] == '&') { poz++; w = neg() && w; } return w; }
bool xr() { bool w = kon(); while (poz < s.size() && s[poz] == '^') { poz++; w = (kon() != w); } return w; }
bool alt() { bool w = xr(); while (poz < s.size() && s[poz] == '|') { poz++; bool b = xr(); w = w || b; } return w; }

int main() {
    int n;
    cin >> n;
    while (n--) {
        cin >> s;
        int k = 0;
        for (char c : s) if (isalpha(c)) k = max(k, c - 'A' + 1);
        bool taut = true;
        for (maska = 0; maska < (1 << k) && taut; maska++) {
            poz = 0;
            if (!alt()) taut = false;
        }
        cout << (taut ? "TAK" : "NIE") << "\n";
    }
    return 0;
}
