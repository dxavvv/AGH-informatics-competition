#!/usr/bin/env python3
"""Zadanie 40: Bieg (etap III, 2024/2025).

Po wypiciu napoju (we wsi o numerze podzielnym przez 7, pierwszej takiej na
trasie) czas dalszej drogi maleje 10-krotnie. Dijkstra po stanach
(wieś, czy napój wypity); czasy w dziesiątych częściach minuty (całkowite).
"""
import heapq
import sys


def rozwiazanie(v, krawedzie, s, t):
    graf = [[] for _ in range(v)]
    for a, b, w in krawedzie:
        graf[a].append((b, w))
        graf[b].append((a, w))
    INF = float("inf")
    dist = [[INF, INF] for _ in range(v)]
    start_flaga = 1 if s % 7 == 0 else 0
    dist[s][start_flaga] = 0
    kopiec = [(0, s, start_flaga)]
    while kopiec:
        d, x, f = heapq.heappop(kopiec)
        if d > dist[x][f]:
            continue
        for y, w in graf[x]:
            nf = f or (y % 7 == 0)
            nd = d + (w if f else 10 * w)  # koszt w dziesiątych minuty
            if nd < dist[y][nf]:
                dist[y][nf] = nd
                heapq.heappush(kopiec, (nd, y, nf))
    return min(dist[t])


def main():
    d = list(map(int, sys.stdin.read().split()))
    v, e, s, t = d[:4]
    kr = [tuple(d[4 + 3 * i:7 + 3 * i]) for i in range(e)]
    wynik = rozwiazanie(v, kr, s, t)
    print(f"{wynik // 10}.{wynik % 10}")


if __name__ == "__main__":
    main()
