#!/usr/bin/env python3
"""Zadanie 46: Podciąg (etap III, 2023/2024).

W spójnym fragmencie długości K (1 < K < N) wstawiamy między elementy
operatory + i * tak, by sąsiednie operatory różniły się (więc występują
naprzemiennie: dwa możliwe wzorce). Szukamy wyrażenia będącego liczbą
pierwszą o największym stosunku wartość / K; remis -> pierwszy od lewej.
"""
import sys
from fractions import Fraction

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


def wartosc(f, plus_pierwszy):
    suma, iloczyn = 0, f[0]
    for j in range(len(f) - 1):
        mnoz = (j % 2 == 1) if plus_pierwszy else (j % 2 == 0)
        if mnoz:
            iloczyn *= f[j + 1]
        else:
            suma += iloczyn
            iloczyn = f[j + 1]
    return suma + iloczyn


def napis(f, plus_pierwszy):
    czesci = [str(f[0])]
    for j in range(len(f) - 1):
        mnoz = (j % 2 == 1) if plus_pierwszy else (j % 2 == 0)
        czesci.append("*" if mnoz else "+")
        czesci.append(str(f[j + 1]))
    return "".join(czesci)


def rozwiazanie(a):
    n = len(a)
    najlepszy = None
    for start in range(n):
        for k in range(2, n):
            if start + k > n:
                break
            f = a[start:start + k]
            for plus_pierwszy in (True, False):
                w = wartosc(f, plus_pierwszy)
                if najlepszy is not None and Fraction(w, k) <= najlepszy[0]:
                    continue
                if pierwsza(w):
                    najlepszy = (Fraction(w, k), napis(f, plus_pierwszy))
    return None if najlepszy is None else najlepszy[1]


def main():
    d = list(map(int, sys.stdin.read().split()))
    w = rozwiazanie(d[1:1 + d[0]])
    print("BRAK" if w is None else w)


if __name__ == "__main__":
    main()
