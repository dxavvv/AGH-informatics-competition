#!/usr/bin/env python3
"""Zadanie 55: Odd Divisor (etap III, 2020/2021).

f(x) = największy nieparzysty dzielnik x. Dla nieparzystych f(x) = x, dla
parzystych f(2y) = f(y). Stąd S(N) = (liczba nieparzystych <= N)^2 + S(N//2).
"""
import sys


def rozwiazanie(n):
    suma = 0
    while n:
        m = (n + 1) // 2  # nieparzyste 1,3,...: suma = m^2
        suma += m * m
        n //= 2
    return suma


def main():
    print(rozwiazanie(int(sys.stdin.read().split()[0])))


if __name__ == "__main__":
    main()
