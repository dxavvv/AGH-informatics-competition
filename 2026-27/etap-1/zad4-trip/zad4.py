#!/usr/bin/env python3
"""Zadanie 04: Trip (etap I, 2026/2027).

Najkrótsza ścieżka z s do d, w której wagi krawędzi ściśle maleją.
Krawędzie przetwarzamy od najcięższej do najlżejszej (relaksacja typu DP).
"""
import sys

NIESKONCZONOSC = float("inf")


def rozwiazanie(v, krawedzie, s, d):
    # dist[x] = najkrótsza długość ścieżki z s do x, której ostatnia
    # krawędź jest nie lżejsza niż aktualnie przetwarzana waga.
    dist = [NIESKONCZONOSC] * v
    dist[s] = 0
    krawedzie = sorted(krawedzie, key=lambda e: -e[2])
    i = 0
    while i < len(krawedzie):
        j = i
        while j < len(krawedzie) and krawedzie[j][2] == krawedzie[i][2]:
            j += 1  # grupa krawędzi o tej samej wadze (nie wolno ich łączyć)
        nowe = dist[:]
        for a, b, w in krawedzie[i:j]:
            nowe[b] = min(nowe[b], dist[a] + w)
            nowe[a] = min(nowe[a], dist[b] + w)
        dist = nowe
        i = j
    return dist[d]


def main():
    dane = list(map(int, sys.stdin.read().split()))
    v, e, s, d = dane[:4]
    krawedzie = [tuple(dane[4 + 3 * k:7 + 3 * k]) for k in range(e)]
    wynik = rozwiazanie(v, krawedzie, s, d)
    print("BRAK" if wynik == NIESKONCZONOSC else wynik)


if __name__ == "__main__":
    main()
