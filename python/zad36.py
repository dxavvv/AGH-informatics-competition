#!/usr/bin/env python3
"""Zadanie 36: Kwadrat magiczny (etap III, 2025/2026).

Ktoś zamienił miejscami dwa pola poprawnego kwadratu magicznego. Wypisujemy
sumę współrzędnych (wiersz+kolumna, indeksy od 0) obu zamienionych pól.
Suma magiczna S = suma wszystkich / N. Kandydaci to pola leżące na liniach
(wiersz/kolumna/przekątna) o złej sumie; parę sprawdzamy w O(1).
"""
import sys


def rozwiazanie(a):
    n = len(a)
    s = sum(map(sum, a)) // n
    # linie: wiersze 0..n-1, kolumny n..2n-1, przekątne 2n (główna) i 2n+1
    sumy = [0] * (2 * n + 2)
    for i in range(n):
        for j in range(n):
            sumy[i] += a[i][j]
            sumy[n + j] += a[i][j]
            if i == j:
                sumy[2 * n] += a[i][j]
            if i + j == n - 1:
                sumy[2 * n + 1] += a[i][j]

    def linie(r, c):
        l = [r, n + c]
        if r == c:
            l.append(2 * n)
        if r + c == n - 1:
            l.append(2 * n + 1)
        return l

    zle = {i for i, v in enumerate(sumy) if v != s}
    if not zle:
        return 0
    kandydaci = [(r, c) for r in range(n) for c in range(n)
                 if any(l in zle for l in linie(r, c))]
    for x in range(len(kandydaci)):
        r1, c1 = kandydaci[x]
        for y in range(x + 1, len(kandydaci)):
            r2, c2 = kandydaci[y]
            delta = a[r2][c2] - a[r1][c1]
            if delta == 0:
                continue
            zmiany = {}
            for l in linie(r1, c1):
                zmiany[l] = zmiany.get(l, 0) + delta
            for l in linie(r2, c2):
                zmiany[l] = zmiany.get(l, 0) - delta
            if zle <= zmiany.keys() and all(sumy[l] + d == s for l, d in zmiany.items()):
                return r1 + c1 + r2 + c2
    return -1


def main():
    d = list(map(int, sys.stdin.read().split()))
    n = d[0]
    a = [d[1 + i * n:1 + (i + 1) * n] for i in range(n)]
    print(rozwiazanie(a))


if __name__ == "__main__":
    main()
