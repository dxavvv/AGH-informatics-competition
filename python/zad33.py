#!/usr/bin/env python3
"""Zadanie 33: Król i pionki (etap I, 2019/2020).

Król porusza się o 1 pole w 8 kierunkach: odległość = max(|dr|,|dc|).
Szukamy najkrótszej drogi (0,0) -> pionki w dowolnej kolejności -> (N-1,N-1),
czyli wariantu TSP. Dla M <= 13 dokładnie (Held-Karp, bitmaski).
Dla większego M heurystyka (najbliższy sąsiad + 2-opt): wynik może być
nieoptymalny, bo problem jest NP-trudny.
"""
import sys

LIMIT_DOKLADNY = 13


def odl(a, b):
    return max(abs(a[0] - b[0]), abs(a[1] - b[1]))


def dokladnie(start, koniec, p):
    m = len(p)
    if m == 0:
        return odl(start, koniec)
    NIESK = float("inf")
    dp = [[NIESK] * m for _ in range(1 << m)]
    for i in range(m):
        dp[1 << i][i] = odl(start, p[i])
    for maska in range(1 << m):
        for i in range(m):
            v = dp[maska][i]
            if v == NIESK:
                continue
            for j in range(m):
                if not maska >> j & 1:
                    nm = maska | 1 << j
                    nv = v + odl(p[i], p[j])
                    if nv < dp[nm][j]:
                        dp[nm][j] = nv
    pelna = (1 << m) - 1
    return min(dp[pelna][i] + odl(p[i], koniec) for i in range(m))


def heurystyka(start, koniec, p):
    reszta = p[:]
    trasa = [start]
    while reszta:
        nast = min(reszta, key=lambda x: odl(trasa[-1], x))
        reszta.remove(nast)
        trasa.append(nast)
    trasa.append(koniec)
    poprawa = True
    while poprawa:  # 2-opt z ustalonymi końcami
        poprawa = False
        for i in range(1, len(trasa) - 1):
            for j in range(i + 1, len(trasa) - 1):
                przed = odl(trasa[i - 1], trasa[i]) + odl(trasa[j], trasa[j + 1])
                po = odl(trasa[i - 1], trasa[j]) + odl(trasa[i], trasa[j + 1])
                if po < przed:
                    trasa[i:j + 1] = trasa[i:j + 1][::-1]
                    poprawa = True
    return sum(odl(trasa[i], trasa[i + 1]) for i in range(len(trasa) - 1))


def rozwiazanie(n, pionki):
    p = list({tuple(x) for x in pionki})
    start, koniec = (0, 0), (n - 1, n - 1)
    if len(p) <= LIMIT_DOKLADNY:
        return dokladnie(start, koniec, p)
    return heurystyka(start, koniec, p)


def main():
    d = list(map(int, sys.stdin.read().split()))
    n, m = d[0], d[1]
    pionki = [(d[2 + 2 * i], d[3 + 2 * i]) for i in range(m)]
    print(rozwiazanie(n, pionki))


if __name__ == "__main__":
    main()
