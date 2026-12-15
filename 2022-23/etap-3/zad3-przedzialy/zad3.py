#!/usr/bin/env python3
"""Zadanie 51: Przedziały (etap III, 2022/2023).

Przedziały generuje funkcja gen(X, Y) (generator liniowy mod 2^32).
Szukamy przedziału zawierającego najwięcej innych przedziałów
([a_j,b_j] w [a_i,b_i], j != i; identyczne przedziały liczą się).
Przetwarzamy przedziały malejąco po a (grupami równych a) i drzewem
Fenwicka po b liczymy, ile wcześniej dodanych ma b_j <= b_i.
"""
import sys


def generuj(x, y):
    p = 6
    przedzialy = []
    for _ in range(x):
        while True:
            p = (p * 134775813 + 1) % 4294967296
            a = p % y
            p = (p * 134775813 + 1) % 4294967296
            b = p % y
            if b >= a:
                break
        przedzialy.append((a, b))
    return przedzialy


def rozwiazanie(przedzialy, y):
    n = len(przedzialy)
    fen = [0] * (y + 2)

    def dodaj(i):
        i += 1
        while i <= y + 1:
            fen[i] += 1
            i += i & -i

    def suma(i):  # liczba dodanych z b <= i
        i += 1
        s = 0
        while i > 0:
            s += fen[i]
            i -= i & -i
        return s

    kolejnosc = sorted(range(n), key=lambda i: -przedzialy[i][0])
    najlepszy = 0
    i = 0
    while i < n:
        j = i
        a = przedzialy[kolejnosc[i]][0]
        while j < n and przedzialy[kolejnosc[j]][0] == a:
            dodaj(przedzialy[kolejnosc[j]][1])
            j += 1
        for t in range(i, j):
            najlepszy = max(najlepszy, suma(przedzialy[kolejnosc[t]][1]) - 1)  # bez siebie
        i = j
    return najlepszy


def main():
    d = sys.stdin.read().split()
    x, y = int(d[0]), int(d[1])
    print(rozwiazanie(generuj(x, y), y))


if __name__ == "__main__":
    main()
