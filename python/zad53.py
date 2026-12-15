#!/usr/bin/env python3
"""Zadanie 53: Przelot (etap III, 2022/2023).

Planety w pobliżu osobliwości są połączone przelotem w czasie 0. Dodajemy
wierzchołek pomocniczy połączony krawędziami o wadze 0 ze wszystkimi takimi
planetami i uruchamiamy Dijkstrę z A do B.
"""
import heapq
import sys


def rozwiazanie(n, krawedzie, osobliwosci, a, b):
    graf = [[] for _ in range(n + 1)]
    for u, v, t in krawedzie:
        graf[u].append((v, t))
        graf[v].append((u, t))
    for p in osobliwosci:
        graf[p].append((n, 0))
        graf[n].append((p, 0))
    dist = [float("inf")] * (n + 1)
    dist[a] = 0
    kopiec = [(0, a)]
    while kopiec:
        d, x = heapq.heappop(kopiec)
        if d > dist[x]:
            continue
        for y, t in graf[x]:
            if d + t < dist[y]:
                dist[y] = d + t
                heapq.heappush(kopiec, (d + t, y))
    return dist[b]


def main():
    d = list(map(int, sys.stdin.read().split()))
    n, e, s, a, b = d[:5]
    kr = [tuple(d[5 + 3 * i:8 + 3 * i]) for i in range(e)]
    os_ = d[5 + 3 * e:5 + 3 * e + s]
    w = rozwiazanie(n, kr, os_, a, b)
    print("BRAK" if w == float("inf") else w)


if __name__ == "__main__":
    main()
