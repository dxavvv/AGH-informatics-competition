#!/usr/bin/env python3
"""Zadanie 22: Liczba pierwsza (etap I, 2022/2023).

Najmniejsza liczba pierwsza o sumie cyfr N i cyfrach niemalejących.
Dla N podzielnego przez 3 (N != 3) liczba byłaby podzielna przez 3 -> BRAK.
Przeglądamy rosnące długości, a w obrębie długości ciągi cyfr w
kolejności leksykograficznej (= rosnąco liczbowo).
"""
import sys

BAZY = (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37)
MAKS_DLUGOSC = 60


def pierwsza(n):
    if n < 2:
        return False
    for p in BAZY:
        if n % p == 0:
            return n == p
    d, s = n - 1, 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for a in BAZY:
        x = pow(a, d, n)
        if x in (1, n - 1):
            continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True


def generuj(dl, suma, min_c):
    """Niemalejące ciągi cyfr o długości dl i sumie suma, rosnąco."""
    if dl == 0:
        if suma == 0:
            yield ""
        return
    for c in range(min_c, 10):
        if c * dl > suma:
            break
        if suma - c > 9 * (dl - 1):
            continue
        for reszta in generuj(dl - 1, suma - c, c):
            yield str(c) + reszta


def rozwiazanie(n):
    if n % 3 == 0 and n != 3:
        return None
    for dl in range(-(-n // 9), MAKS_DLUGOSC + 1):
        for s in generuj(dl, n, 1):
            if pierwsza(int(s)):
                return s
    return None


def main():
    w = rozwiazanie(int(sys.stdin.read().split()[0]))
    print("BRAK" if w is None else w)


if __name__ == "__main__":
    main()
