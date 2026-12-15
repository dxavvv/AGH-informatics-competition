#!/usr/bin/env python3
"""Zadanie 62: Kwadrat z największą liczbą punktów (etap III, 2018/2019).

Kwadrat o boku M (domknięty, osie równoległe). Punkty sortujemy po x i
przesuwamy okno x_j - x_i <= M. Dolny bok kwadratu wystarczy wybierać spośród
y punktów: punkt (x,y) pokrywają kwadraty z dolnym bokiem w [y-M, y] --
dodajemy +1 na tym przedziale (po kompresji y). Drzewo przedziałowe
(dodawanie na przedziale, maksimum globalne) bez propagacji.
"""
import sys
from bisect import bisect_left


def rozwiazanie(m, punkty):
    punkty = sorted(punkty)
    ys = sorted({y for _, y in punkty})
    size = 1
    while size < len(ys):
        size *= 2
    mx = [0] * (2 * size)
    d = [0] * (2 * size)

    def zastosuj(p, v):
        mx[p] += v
        if p < size:
            d[p] += v

    def przebuduj(p):
        p >>= 1
        while p:
            mx[p] = max(mx[2 * p], mx[2 * p + 1]) + d[p]
            p >>= 1

    def dodaj(l, r, v):
        l += size
        r += size + 1
        l0, r0 = l, r - 1
        while l < r:
            if l & 1:
                zastosuj(l, v)
                l += 1
            if r & 1:
                r -= 1
                zastosuj(r, v)
            l >>= 1
            r >>= 1
        przebuduj(l0)
        przebuduj(r0)

    zakres = [(bisect_left(ys, y - m), bisect_left(ys, y)) for _, y in punkty]
    wynik = 0
    i = 0
    for j, (x, _) in enumerate(punkty):
        dodaj(*zakres[j], 1)
        while x - punkty[i][0] > m:
            dodaj(*zakres[i], -1)
            i += 1
        wynik = max(wynik, mx[1])
    return wynik


def main():
    d = list(map(int, sys.stdin.buffer.read().split()))
    n, m = d[0], d[1]
    punkty = [(d[2 + 2 * i], d[3 + 2 * i]) for i in range(n)]
    print(rozwiazanie(m, punkty))


if __name__ == "__main__":
    main()
