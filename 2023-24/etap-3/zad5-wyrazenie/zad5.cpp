// Zadanie 48: Wyrażenie (etap III, 2023/2024)
// Parser rekurencyjny: + (niższy priorytet), * (wyższy), nawiasy, litery A-Z.
// Wartość operatorów zależy od samogłosek (AEIOUY) i spółgłosek. Błąd składni -> ERROR.
#include <bits/stdc++.h>
using namespace std;

string s;
size_t poz = 0;
bool blad = false;

bool sam(char c) { return string("AEIOUY").find(c) != string::npos; }

char plus_(char a, char b) {
    if (sam(a) && sam(b)) return min(a, b);
    if (sam(a)) return a;
    if (sam(b)) return b;
    return max(a, b);
}
char razy(char a, char b) {
    if (sam(a) && sam(b)) return max(a, b);
    if (sam(a)) return b;
    if (sam(b)) return a;
    return min(a, b);
}

char wyrazenie();

char czynnik() {
    if (poz >= s.size()) { blad = true; return 'A'; }
    char c = s[poz];
    if (c == '(') {
        poz++;
        char w = wyrazenie();
        if (poz >= s.size() || s[poz] != ')') { blad = true; return 'A'; }
        poz++;
        return w;
    }
    if (c >= 'A' && c <= 'Z') { poz++; return c; }
    blad = true;
    return 'A';
}

char skladnik() {
    char w = czynnik();
    while (!blad && poz < s.size() && s[poz] == '*') { poz++; w = razy(w, czynnik()); }
    return w;
}

char wyrazenie() {
    char w = skladnik();
    while (!blad && poz < s.size() && s[poz] == '+') { poz++; w = plus_(w, skladnik()); }
    return w;
}

int main() {
    cin >> s;
    char w = wyrazenie();
    if (blad || poz != s.size()) cout << "ERROR\n";
    else cout << w << "\n";
    return 0;
}
