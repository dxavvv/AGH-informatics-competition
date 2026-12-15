#!/usr/bin/env python3
"""Zadanie 30: Odcinki (etap I, 2019/2020).

Potrzebujemy N odcinków DL z jak najmniejszej liczby odcinków AL, a przy
tym z minimalną liczbą cięć. Układamy oryginały jeden za drugim (sklejanie
jest darmowe); granice docelowych odcinków wypadają w punktach j*DL.
Cięcie jest potrzebne w każdym punkcie j*DL (j=1..N), który nie jest
granicą oryginału, czyli gdy (j*DL) mod AL != 0.
"""
import sys


def rozwiazanie(n, dl, al):
    return sum(1 for j in range(1, n + 1) if (j * dl) % al != 0)


def main():
    d = list(map(int, sys.stdin.read().split()))
    print(rozwiazanie(d[0], d[1], d[2]))


if __name__ == "__main__":
    main()
