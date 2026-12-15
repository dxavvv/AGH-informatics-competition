#!/usr/bin/env python3
"""Zadanie 42: Skok (etap III, 2024/2025).

Wariant zadania o jajkach: wysokość 1..H, co najwyżej N nieudanych prób.
f(m, e) = liczba wysokości rozróżnialnych m skokami przy e zrzutkach:
f(m, e) = f(m-1, e) + f(m-1, e-1) + 1. Szukamy najmniejszego m z f(m, N) >= H.
"""
import sys


def rozwiazanie(h, n):
    f = [0] * (n + 1)  # f[e] dla bieżącego m
    m = 0
    while f[n] < h:
        m += 1
        for e in range(n, 0, -1):
            f[e] = f[e] + f[e - 1] + 1
    return m


def main():
    d = sys.stdin.read().split()
    print(rozwiazanie(int(d[0]), int(d[1])))


if __name__ == "__main__":
    main()
