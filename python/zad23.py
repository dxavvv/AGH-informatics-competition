#!/usr/bin/env python3
"""Zadanie 23: Ciąg (etap I, 2022/2023).

Najdłuższy spójny fragment (>= 3 elementy) będący ciągiem geometrycznym
liczb wymiernych. Porównujemy kolejne ilorazy a[i+1]/a[i] (jako ułamki).
"""
import sys
from fractions import Fraction


def rozwiazanie(a):
    n = len(a)
    ilorazy = [a[i + 1] / a[i] for i in range(n - 1)]
    najlepszy = 0
    seria = 1  # liczba kolejnych równych ilorazów
    for i in range(1, len(ilorazy)):
        seria = seria + 1 if ilorazy[i] == ilorazy[i - 1] else 1
        najlepszy = max(najlepszy, seria)
    return najlepszy + 1 if najlepszy >= 2 else None  # fragment: seria + 1 elementów


def main():
    d = list(map(int, sys.stdin.read().split()))
    n = d[0]
    a = [Fraction(d[1 + 2 * i], d[2 + 2 * i]) for i in range(n)]
    w = rozwiazanie(a)
    print("BRAK" if w is None else w)


if __name__ == "__main__":
    main()
