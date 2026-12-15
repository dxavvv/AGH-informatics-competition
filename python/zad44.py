#!/usr/bin/env python3
"""Zadanie 44: Ciąg arytmetyczny (etap III, 2023/2024).

Odtwarzamy usunięte wyrazy ciągu arytmetycznego o jak najmniejszej liczbie
wyrazów, czyli o największej różnicy d. Każda różnica kolejnych danych wyrazów
jest wielokrotnością d, więc d = NWD wszystkich różnic (NWD ułamków:
gcd(p/q, r/s) = gcd(p,r) / lcm(q,s) dla ułamków nieskracalnych).
"""
import sys
from fractions import Fraction
from math import gcd


def lcm(a, b):
    return a // gcd(a, b) * b


def rozwiazanie(a):
    roznice = [a[i + 1] - a[i] for i in range(len(a) - 1)]
    niezerowe = [abs(x) for x in roznice if x != 0]
    if not niezerowe:
        return []  # ciąg stały: nic nie trzeba dodawać
    g = niezerowe[0]
    for x in niezerowe[1:]:
        g = Fraction(gcd(g.numerator, x.numerator), lcm(g.denominator, x.denominator))
    wynik = []
    for i, r in enumerate(roznice):
        k = abs(r) // g - 1  # liczba wstawionych wyrazów między a[i] i a[i+1]
        krok = g if r > 0 else -g
        wynik.extend(a[i] + j * krok for j in range(1, int(k) + 1))
    return wynik


def main():
    d = list(map(int, sys.stdin.read().split()))
    n = d[0]
    a = [Fraction(d[1 + 2 * i], d[2 + 2 * i]) for i in range(n)]
    w = rozwiazanie(a)
    print(len(w))
    for x in w:
        print(x.numerator, x.denominator)


if __name__ == "__main__":
    main()
