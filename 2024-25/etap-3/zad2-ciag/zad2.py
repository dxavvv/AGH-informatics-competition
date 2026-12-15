#!/usr/bin/env python3
"""Zadanie 41: Ciąg (etap III, 2024/2025).

Dzielimy ciąg liczb pierwszych na kawałki (kolejne elementy), których sumy
tworzą rosnący ciąg geometryczny o >= 3 wyrazach. Spośród podziałów
wybieramy ten o najmniejszym ilorazie; wypisujemy dwa pierwsze wyrazy.
Ponieważ elementy są dodatnie, po wyborze dwóch pierwszych kawałków cały
podział jest wyznaczony (kolejne granice z sum prefiksowych).
"""
import sys
from fractions import Fraction


def rozwiazanie(c):
    n = len(c)
    pref = [0]
    for x in c:
        pref.append(pref[-1] + x)
    pozycja = {p: i for i, p in enumerate(pref)}  # suma prefiksowa -> indeks
    najlepszy = None
    for i in range(1, n - 1):
        a1 = pref[i]
        for j in range(i + 1, n):
            a2 = pref[j] - pref[i]
            if a2 <= a1:
                continue
            # sprawdzamy dalszy ciąg: a_{k+1} = a_k * a2 / a1
            koniec, a, ok, liczba = j, a2, True, 2
            while koniec < n:
                if a * a2 % a1:
                    ok = False
                    break
                a = a * a2 // a1
                nowy = pref[koniec] + a
                if nowy not in pozycja:
                    ok = False
                    break
                koniec = pozycja[nowy]
                liczba += 1
            if ok and koniec == n and liczba >= 3:
                q = Fraction(a2, a1)
                if najlepszy is None or q < najlepszy[0]:
                    najlepszy = (q, a1, a2)
    return None if najlepszy is None else (najlepszy[1], najlepszy[2])


def main():
    d = list(map(int, sys.stdin.read().split()))
    w = rozwiazanie(d[1:1 + d[0]])
    print("BRAK" if w is None else f"{w[0]} {w[1]}")


if __name__ == "__main__":
    main()
