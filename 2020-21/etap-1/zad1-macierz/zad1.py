#!/usr/bin/env python3
"""Zadanie 24: Macierz – rotacje, zapytania, aktualizacje (etap I, 2020/2021).

Nie obracamy macierzy fizycznie: pamiętamy łączną liczbę obrotów o 90 stopni
(w prawo) mod 4. Zapytanie (R,C) tłumaczymy na współrzędne w macierzy
początkowej; aktualizacje dotyczą współrzędnych macierzy początkowej.
"""
import sys


def oryginalne(r, c, k, n):
    """Współrzędne w macierzy początkowej dla pola (r,c) po k obrotach w prawo."""
    for _ in range(k):
        # po jednym obrocie: nowa[r][c] = stara[n-1-c][r]
        r, c = n - 1 - c, r
    return r, c


def main():
    it = iter(sys.stdin.read().split())
    n, m = int(next(it)), int(next(it))
    a = [[int(next(it)) for _ in range(n)] for _ in range(n)]
    k = 0
    wyjscie = []
    for _ in range(m):
        typ = next(it)
        if typ == "A":
            k = (k + int(next(it)) // 90) % 4
        elif typ == "Q":
            r, c = int(next(it)), int(next(it))
            r, c = oryginalne(r, c, k, n)
            wyjscie.append(a[r][c])
        else:  # U: współrzędne w macierzy początkowej
            r, c, v = int(next(it)), int(next(it)), int(next(it))
            a[r][c] = v
    print("\n".join(map(str, wyjscie)))


if __name__ == "__main__":
    main()
