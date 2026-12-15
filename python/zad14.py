#!/usr/bin/env python3
"""Zadanie 14: Zgodny sąsiad (etap I, 2023/2024).

Liczby są zgodne, gdy mają ten sam zbiór dzielników pierwszych. Zbiór
kodujemy maską bitową (0 ma osobny kod -1: dzieli się przez wszystkie liczby pierwsze).
"""
import sys

PIERWSZE = [p for p in range(2, 101) if all(p % d for d in range(2, p))]


def kod(x):
    if x == 0:
        return -1
    m = 0
    for i, p in enumerate(PIERWSZE):
        if x % p == 0:
            m |= 1 << i
    return m


def rozwiazanie(n, a1):
    kody = {}
    t = []
    a = a1
    for _ in range(n * n):
        t.append(kody.setdefault(a, kod(a)))
        a = (3 * a) % 53
    wynik = 0
    for i in range(n):
        for j in range(n):
            c = t[i * n + j]
            if ((j > 0 and t[i * n + j - 1] == c) or (j < n - 1 and t[i * n + j + 1] == c)
                    or (i > 0 and t[(i - 1) * n + j] == c) or (i < n - 1 and t[(i + 1) * n + j] == c)):
                wynik += 1
    return wynik


def main():
    d = sys.stdin.read().split()
    print(rozwiazanie(int(d[0]), int(d[1])))


if __name__ == "__main__":
    main()
