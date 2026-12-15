#!/usr/bin/env python3
"""Zadanie 59: Ostatnia niezerowa cyfra silni (etap III, 2018/2019).

n! = 10^b * m, b = v5(n!). Dla n >= 2 m jest parzyste, więc wystarczy m mod 5.
m mod 5 = H(n) * 3^b (3 = 2^{-1} mod 5), gdzie H(n) = (n!/5^b) mod 5 spełnia
H(n) = (-1)^{n//5} * (n mod 5)! * H(n//5). Cyfra = parzysta liczba o tej reszcie mod 5.
"""
import sys

SILNIA = [1, 1, 2, 6, 24]


def rozwiazanie(n):
    if n < 2:
        return 1
    h, k = 1, n
    while k:
        h = h * SILNIA[k % 5] * (-1 if (k // 5) % 2 else 1) % 5
        k //= 5
    b, k = 0, n
    while k:
        k //= 5
        b += k
    r = h * pow(3, b, 5) % 5
    return r if r % 2 == 0 else r + 5


def main():
    print(rozwiazanie(int(sys.stdin.read().split()[0])))


if __name__ == "__main__":
    main()
