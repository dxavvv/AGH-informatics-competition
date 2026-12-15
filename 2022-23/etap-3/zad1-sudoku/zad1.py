#!/usr/bin/env python3
"""Zadanie 49: Sudoku (etap III, 2022/2023).

W poprawnym sudoku zamieniono dwa małe kwadraty 3x3 (numerowane wierszami
1..9). Próbujemy wszystkie 36 par; poprawne sudoku po zamianie wskazuje parę.
"""
import sys
from itertools import combinations


def poprawne(t):
    cel = set(range(1, 10))
    for i in range(9):
        if set(t[i]) != cel or {t[r][i] for r in range(9)} != cel:
            return False
    for br in range(0, 9, 3):
        for bc in range(0, 9, 3):
            if {t[br + i][bc + j] for i in range(3) for j in range(3)} != cel:
                return False
    return True


def zamien(t, a, b):
    s = [w[:] for w in t]
    ra, ca = divmod(a, 3)
    rb, cb = divmod(b, 3)
    for i in range(3):
        for j in range(3):
            s[3 * ra + i][3 * ca + j], s[3 * rb + i][3 * cb + j] = \
                t[3 * rb + i][3 * cb + j], t[3 * ra + i][3 * ca + j]
    return s


def rozwiazanie(t):
    for a, b in combinations(range(9), 2):
        if poprawne(zamien(t, a, b)):
            return a + 1, b + 1
    return None


def main():
    d = list(map(int, sys.stdin.read().split()))
    t = [d[9 * i:9 * i + 9] for i in range(9)]
    w = rozwiazanie(t)
    print("BRAK" if w is None else f"{w[0]} {w[1]}")


if __name__ == "__main__":
    main()
