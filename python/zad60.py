#!/usr/bin/env python3
"""Zadanie 60: Super palindromy pierwsze (etap III, 2018/2019).

Liczba jest super palindromem pierwszym, gdy po odrzucaniu par skrajnych cyfr
zawsze pozostaje palindromem pierwszym. Budujemy je od środka: rdzenie 2,3,5,7
(nieparzysta długość) i 11 (parzysta), potem obustronnie dokładamy cyfrę d
(1..9): d*10^(L+1) + 10*x + d, zostawiając tylko liczby pierwsze.
"""
import sys

BAZY = (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37)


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


def rozwiazanie(gran):
    wszystkie = []
    warstwa = [(x, 1) for x in (2, 3, 5, 7)] + [(11, 2)]
    while warstwa:
        nowa = []
        for x, l in warstwa:
            if x < gran:
                wszystkie.append(x)
            for d in range(1, 10):
                y = d * 10 ** (l + 1) + 10 * x + d
                if y < gran and pierwsza(y):
                    nowa.append((y, l + 2))
        warstwa = nowa
    return len(wszystkie)


def main():
    print(rozwiazanie(int(sys.stdin.read().split()[0])))


if __name__ == "__main__":
    main()
