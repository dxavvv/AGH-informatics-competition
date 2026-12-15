#!/usr/bin/env python3
"""Zadanie 50: Przekątne (etap III, 2022/2023).

Ciąg: A1 = A2 = 1, A_n = (A_{n-2} mod 10) + A_{n-1}. Wypełniamy tablicę NxN
spiralą zgodną z ruchem wskazówek zegara od lewego górnego rogu, zaczynając
od wyrazu o numerze P. Wynik: suma pól leżących na przekątnych (środek raz).
"""
import sys


def rozwiazanie(n, p):
    a = [0, 1, 1]
    while len(a) < p + n * n:
        a.append(a[-2] % 10 + a[-1])
    wyrazy = iter(a[p:p + n * n])
    t = [[0] * n for _ in range(n)]
    gora, dol, lewo, prawo = 0, n - 1, 0, n - 1
    while gora <= dol and lewo <= prawo:
        for c in range(lewo, prawo + 1):
            t[gora][c] = next(wyrazy)
        gora += 1
        for r in range(gora, dol + 1):
            t[r][prawo] = next(wyrazy)
        prawo -= 1
        if gora <= dol:
            for c in range(prawo, lewo - 1, -1):
                t[dol][c] = next(wyrazy)
            dol -= 1
        if lewo <= prawo:
            for r in range(dol, gora - 1, -1):
                t[r][lewo] = next(wyrazy)
            lewo += 1
    return sum(t[i][i] + t[i][n - 1 - i] for i in range(n)) - (t[n // 2][n // 2] if n % 2 else 0)


def main():
    d = sys.stdin.read().split()
    print(rozwiazanie(int(d[0]), int(d[1])))


if __name__ == "__main__":
    main()
