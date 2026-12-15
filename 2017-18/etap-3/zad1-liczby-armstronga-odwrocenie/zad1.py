#!/usr/bin/env python3
"""Zadanie 65: Liczby Armstronga – odwrócenie (etap III, 2017/2018).

Dla liczby N-cyfrowej suma N-tych potęg jej cyfr daje n (też N-cyfrowe), więc
N = liczba cyfr n. Suma nie zależy od kolejności cyfr: przeglądamy multizbiory
N cyfr (C(N+9,9) <= ok. 170 tys. dla N=11), a z pasujących bierzemy cyfry
ułożone malejąco (największa liczba).
"""
import sys
from itertools import combinations_with_replacement


def rozwiazanie(n):
    k = len(str(n))
    pot = [d ** k for d in range(10)]
    wynik = -1
    for kombinacja in combinations_with_replacement(range(9, -1, -1), k):
        if sum(pot[d] for d in kombinacja) == n and kombinacja[0] != 0:
            wynik = max(wynik, int("".join(map(str, kombinacja))))
    return wynik


def main():
    print(rozwiazanie(int(sys.stdin.read().split()[0])))


if __name__ == "__main__":
    main()
