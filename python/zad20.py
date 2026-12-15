#!/usr/bin/env python3
"""Zadanie 20: Liczby złożone (etap I, 2022/2023).

Liczby binarne z dokładnie A zerami i B jedynkami, zaczynające się od 1.
Liczymy te, które są złożone. Wszystkie takie liczby to 1 na początku
i dowolne rozmieszczenie pozostałych B-1 jedynek na A+B-1 pozycjach.
"""
import sys
from itertools import combinations


def rozwiazanie(a, b):
    dl = a + b
    maks = 1 << dl
    sito = bytearray([1]) * maks  # sito[x] = 1 <=> x pierwsza (po przesianiu)
    sito[0] = sito[1] = 0
    for i in range(2, int(maks ** 0.5) + 1):
        if sito[i]:
            sito[i * i::i] = bytearray(len(range(i * i, maks, i)))
    wynik = 0
    for poz in combinations(range(dl - 1), b - 1):
        x = 1 << (dl - 1)
        for p in poz:
            x |= 1 << p
        if x > 1 and not sito[x]:
            wynik += 1
    return wynik


def main():
    d = sys.stdin.read().split()
    print(rozwiazanie(int(d[0]), int(d[1])))


if __name__ == "__main__":
    main()
