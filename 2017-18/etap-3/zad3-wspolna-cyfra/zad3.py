#!/usr/bin/env python3
"""Zadanie 67: Wspólna cyfra (etap III, 2017/2018).

Najdłuższy spójny fragment liczb mających wspólną cyfrę. Dla każdej cyfry d
liczymy najdłuższą serię kolejnych liczb zawierających d; wynik = maksimum.
Wejście: opcjonalnie N, potem liczby (rozdzielone białymi znakami).
"""
import sys


def rozwiazanie(liczby):
    najlepszy = 0
    biezace = [0] * 10
    for x in liczby:
        cyfry = set(x)
        for d in range(10):
            if str(d) in cyfry:
                biezace[d] += 1
                if biezace[d] > najlepszy:
                    najlepszy = biezace[d]
            else:
                biezace[d] = 0
    return najlepszy


def main():
    t = sys.stdin.read().split()
    if len(t) > 1 and t[0].isdigit() and int(t[0]) == len(t) - 1:
        t = t[1:]  # pierwsza liczba to N
    print(rozwiazanie(t))


if __name__ == "__main__":
    main()
