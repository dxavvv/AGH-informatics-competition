#!/usr/bin/env python3
"""Zadanie 26: Pary (etap I, 2020/2021).

Element ma parę, gdy istnieje element o INNEJ wartości w [A-K, A+K].
Sortujemy unikalne wartości; wystarczy sprawdzić najbliższych sąsiadów.
"""
import sys
from collections import Counter


def rozwiazanie(a, k):
    licznik = Counter(a)
    w = sorted(licznik)
    wynik = 0
    for i, x in enumerate(w):
        ma = (i > 0 and x - w[i - 1] <= k) or (i + 1 < len(w) and w[i + 1] - x <= k)
        if ma:
            wynik += licznik[x]
    return wynik


def main():
    d = list(map(int, sys.stdin.read().split()))
    n, k = d[0], d[1]
    print(rozwiazanie(d[2:2 + n], k))


if __name__ == "__main__":
    main()
