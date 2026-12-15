#!/usr/bin/env python3
"""Zadanie 08: Skoczek (etap I, 2025/2026).

BFS po stanach (pole, energia). Skok z i do j>i kosztuje j-i energii;
po wylądowaniu dodajemy napój z pola j.
"""
import sys
from collections import deque


def rozwiazanie(c):
    n = len(c)
    odl = {(0, c[0]): 0}
    kolejka = deque([(0, c[0])])
    while kolejka:
        i, e = kolejka.popleft()
        d = odl[(i, e)]
        if i == n - 1:
            return d
        for j in range(i + 1, min(n - 1, i + e) + 1):
            stan = (j, e - (j - i) + c[j])
            if stan not in odl:
                odl[stan] = d + 1
                kolejka.append(stan)
    return None


def main():
    dane = list(map(int, sys.stdin.read().split()))
    w = rozwiazanie(dane[1:1 + dane[0]])
    print("BRAK" if w is None else w)


if __name__ == "__main__":
    main()
