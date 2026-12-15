#!/usr/bin/env python3
"""Zadanie 61: Cyfry pierwiastka (etap III, 2018/2019).

Suma n kolejnych cyfr po przecinku liczby sqrt(m): isqrt(m * 10^(2n)) daje
sqrt(m) * 10^n obcięte do całości; jego ostatnie n cyfr to cyfry po przecinku.
"""
import sys
from math import isqrt


def rozwiazanie(m, n):
    w = isqrt(m * 10 ** (2 * n))
    cyfry = str(w).zfill(n)[-n:]
    return sum(map(int, cyfry))


def main():
    d = sys.stdin.read().split()
    print(rozwiazanie(int(d[0]), int(d[1])))


if __name__ == "__main__":
    main()
