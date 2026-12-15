#!/usr/bin/env python3
"""Zadanie 37: Liczby Armstronga (etap III, 2025/2026).

Liczba n jest zbliżona do liczby Armstronga, gdy suma S cyfr podniesionych do
potęgi k (k = liczba cyfr) różni się od n co najwyżej cyfrą jedności, czyli
S // 10 == n // 10 (np. 13: S=10, 46 nie: S=52). Zliczamy takie n < N.
Zamiast przeglądać wszystkie n (do 10^10), dla każdego multizbioru k cyfr
liczymy S = suma d^k; szukane n leży w tej samej dziesiątce co S.
"""
import sys
from itertools import combinations_with_replacement


def f(n, k):
    return sum(int(c) ** k for c in str(n))


def rozwiazanie(gran):
    znalezione = set()
    for k in range(1, len(str(gran - 1)) + 1 if gran > 1 else 1):
        for cyfry in combinations_with_replacement(range(10), k):
            s = sum(d ** k for d in cyfry)
            for n in range(s // 10 * 10, s // 10 * 10 + 10):
                if 1 <= n < gran and len(str(n)) == k and f(n, k) // 10 == n // 10:
                    znalezione.add(n)
    return len(znalezione)


def main():
    print(rozwiazanie(int(sys.stdin.read().split()[0])))


if __name__ == "__main__":
    main()
