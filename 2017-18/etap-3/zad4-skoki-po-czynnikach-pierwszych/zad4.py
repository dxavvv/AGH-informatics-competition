#!/usr/bin/env python3
"""Zadanie 68: Skoki po czynnikach pierwszych (etap III, 2017/2018).

Z pozycji i można skoczyć o k do przodu, gdzie k to czynnik pierwszy T[i]
mniejszy od T[i]. Najmniej skoków z 0 do N-1: BFS; czynniki z sita SPF.
"""
import sys
from collections import deque


def rozwiazanie(t):
    n = len(t)
    m = max(t) + 1
    spf = list(range(m))
    for i in range(2, int(m ** 0.5) + 1):
        if spf[i] == i:
            for j in range(i * i, m, i):
                if spf[j] == j:
                    spf[j] = i
    dist = [-1] * n
    dist[0] = 0
    q = deque([0])
    while q:
        i = q.popleft()
        if i == n - 1:
            return dist[i]
        x = t[i]
        while x > 1:
            p = spf[x]
            while x % p == 0:
                x //= p
            if p < t[i] and i + p < n and dist[i + p] < 0:
                dist[i + p] = dist[i] + 1
                q.append(i + p)
    return dist[n - 1]


def main():
    d = list(map(int, sys.stdin.buffer.read().split()))
    n = d[0]
    print(rozwiazanie(d[1:1 + n]))


if __name__ == "__main__":
    main()
