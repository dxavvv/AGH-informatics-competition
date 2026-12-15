#!/usr/bin/env python3
"""Zadanie 17: Wyspy (etap I, 2023/2024).

Najtańsza trasa A -> B, w której na każdej wyspie pośredniej zmieniamy
środek transportu (koszt 8 = samolot, 5 = prom, 1 = most).
Dijkstra po stanach (wyspa, ostatni środek transportu).
"""
import heapq
import sys


def rozwiazanie(n, a, b, mac):
    INF = float("inf")
    dist = {}
    kopiec = [(0, a, 0)]  # (koszt, wyspa, ostatni koszt/środek; 0 = start)
    while kopiec:
        d, v, ost = heapq.heappop(kopiec)
        if (v, ost) in dist:
            continue
        dist[(v, ost)] = d
        if v == b:
            return d
        for u in range(n):
            c = mac[v][u]
            if c and c != ost:  # zmiana środka transportu
                heapq.heappush(kopiec, (d + c, u, c))
    return -1


def main():
    d = list(map(int, sys.stdin.read().split()))
    n, a, b = d[:3]
    mac = [d[3 + i * n:3 + (i + 1) * n] for i in range(n)]
    print(rozwiazanie(n, a, b, mac))


if __name__ == "__main__":
    main()
