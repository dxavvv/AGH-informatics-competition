#!/usr/bin/env python3
"""Zadanie 47: Prostokąty (etap III, 2023/2024).

Wybieramy prostokąty o maksymalnej łącznej powierzchni (b-a)*h tak, by
przedziały [a,b] nie zachodziły na siebie (styk w punkcie dozwolony), a
łączny koszt <= K. DP: prostokąty posortowane po końcu b;
dp[i][c] = max(dp[i-1][c], pole_i + dp[p(i)][c - w_i]), gdzie p(i) =
liczba prostokątów kończących się nie później niż a_i.
"""
import sys
from array import array
from bisect import bisect_right


def rozwiazanie(k, prost):
    n = len(prost)
    kolejnosc = sorted(range(n), key=lambda i: prost[i][1])
    r = [prost[i] for i in kolejnosc]
    konce = [x[1] for x in r]
    c_max = min(k, sum(x[3] for x in r))
    dp = [array("q", [0]) * (c_max + 1)]
    poprz = [0] * (n + 1)
    for i, (a, b, h, w) in enumerate(r, start=1):
        p = bisect_right(konce, a, 0, i - 1)
        poprz[i] = p
        pole = (b - a) * h
        wiersz = dp[i - 1][:]
        if w <= c_max:
            wiersz[w:] = array("q", [max(x, y + pole) for x, y in
                                     zip(dp[i - 1][w:], dp[p][:c_max + 1 - w])])
        dp.append(wiersz)
    wybrane = []
    i, c = n, c_max
    while i > 0:
        if dp[i][c] == dp[i - 1][c]:
            i -= 1
        else:
            wybrane.append(kolejnosc[i - 1])
            c -= r[i - 1][3]
            i = poprz[i]
    return sorted(wybrane)


def main():
    d = list(map(int, sys.stdin.read().split()))
    n, k = d[0], d[1]
    prost = [tuple(d[2 + 4 * i:6 + 4 * i]) for i in range(n)]
    w = rozwiazanie(k, prost)
    print(len(w))
    for x in w:
        print(x)


if __name__ == "__main__":
    main()
