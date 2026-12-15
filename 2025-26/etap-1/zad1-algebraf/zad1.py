#!/usr/bin/env python3
"""Zadanie 05: Algebraf (etap I, 2025/2026).

Rozwiązujemy łamigłówkę, w której litery zastępują cyfry 1-9 (różne litery
to różne cyfry). Przeszukujemy wszystkie przypisania z nawrotami.
"""
import sys


def rozwiazanie(rownania):
    # Litery to A..max; każde równanie sprowadzamy do sumy współczynników = 0.
    maks = max(ord(c) for r in rownania for c in r if c.isalpha()) - ord("A") + 1
    wsp = []
    for r in rownania:
        a, reszta = r.split("+")
        b, w = reszta.split("=")
        t = [0] * maks
        for slowo, znak in ((a, 1), (b, 1), (w, -1)):
            for p, c in enumerate(reversed(slowo)):
                t[ord(c) - 65] += znak * 10 ** p
        wsp.append(t)
    wyniki = []

    def dfs(i, uzyte, cyfry):
        if len(wyniki) > 1:
            return
        if i == maks:
            if all(sum(t[k] * cyfry[k] for k in range(maks)) == 0 for t in wsp):
                wyniki.append(cyfry[:])
            return
        for d in range(1, 10):
            if not uzyte >> d & 1:
                cyfry.append(d)
                dfs(i + 1, uzyte | 1 << d, cyfry)
                cyfry.pop()

    dfs(0, 0, [])
    return "".join(map(str, wyniki[0])) if len(wyniki) == 1 else "BRAK"


def main():
    dane = sys.stdin.read().split()
    n = int(dane[0])
    print(rozwiazanie(dane[1:1 + n]))


if __name__ == "__main__":
    main()
