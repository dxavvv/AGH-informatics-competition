#!/usr/bin/env python3
"""Zadanie 31: Ukryte liczby pierwsze (etap I, 2019/2020).

Z każdego wiersza wybieramy jedną cyfrę; sklejone cyfry (z możliwymi
zerami wiodącymi) tworzą liczbę. Liczymy różne liczby pierwsze.
Kombinacji jest co najwyżej 7^7 = 823543; sito do 10^R.
"""
import sys
from itertools import product


def rozwiazanie(wiersze):
    r = len(wiersze)
    gran = 10 ** r
    sito = bytearray([1]) * gran
    sito[0:2] = b"\x00\x00"
    for i in range(2, int(gran ** 0.5) + 1):
        if sito[i]:
            sito[i * i::i] = bytearray(len(range(i * i, gran, i)))
    liczby = set()
    for kombinacja in product(*[sorted(set(w)) for w in wiersze]):
        x = int("".join(kombinacja))
        if sito[x]:
            liczby.add(x)
    return len(liczby)


def main():
    d = sys.stdin.read().split()
    r = int(d[0])
    print(rozwiazanie(d[2:2 + r]))


if __name__ == "__main__":
    main()
