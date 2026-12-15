// Zadanie 27: Jednokwadratowe liczby pierwsze (etap I, 2020/2021)
// K-ta liczba w [L,U] będąca pierwszą i "szczęśliwą" (iteracja sumy kwadratów
// cyfr kończy się na 1). Sito segmentowe do 10^9.
#include <bits/stdc++.h>
using namespace std;

int sk3[1000];

int suma_kwadratow(long long x) {
    return sk3[x % 1000] + sk3[x / 1000 % 1000] + sk3[x / 1000000 % 1000] + sk3[x / 1000000000];
}

int main() {
    long long L, U, K;
    cin >> L >> U >> K;
    for (int x = 0; x < 1000; x++) sk3[x] = (x / 100) * (x / 100) + (x / 10 % 10) * (x / 10 % 10) + (x % 10) * (x % 10);
    // szczęśliwość wartości < 1000
    vector<char> szczesliwa(1000, 0);
    for (int x = 1; x < 1000; x++) {
        int y = x;
        set<int> odw;
        while (y != 1 && !odw.count(y)) { odw.insert(y); y = suma_kwadratow(y); }
        szczesliwa[x] = (y == 1);
    }
    int r = (int)sqrt((double)U) + 1;
    vector<char> male(r + 1, 1);
    vector<int> pierwsze;
    for (int i = 2; i <= r; i++) {
        if (!male[i]) continue;
        pierwsze.push_back(i);
        for (long long j = (long long)i * i; j <= r; j += i) male[j] = 0;
    }
    const long long SEG = 1 << 24;
    vector<char> seg;
    long long licznik = 0;
    for (long long lo = L; lo <= U; lo += SEG) {
        long long hi = min(U, lo + SEG - 1);
        seg.assign(hi - lo + 1, 1);
        for (int p : pierwsze) {
            if ((long long)p * p > hi) break;
            long long start = max((long long)p * p, (lo + p - 1) / p * p);
            for (long long j = start; j <= hi; j += p) seg[j - lo] = 0;
        }
        for (long long x = lo; x <= hi; x++) {
            if (x < 2 || !seg[x - lo]) continue;
            if (szczesliwa[suma_kwadratow(x)] && ++licznik == K) { cout << x << "\n"; return 0; }
        }
    }
    cout << -1 << "\n";
    return 0;
}
