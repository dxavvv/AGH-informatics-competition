#!/usr/bin/env python3
"""Zadanie 09: Number of islands (etap I, 2024/2025).

Liczymy pola lądu, z których nie da się wyjść poza planszę.
BFS od lądów leżących na brzegu; pozostałe lądy są szukane.
"""
import sys
from collections import deque


def rozwiazanie(g):
    m, n = len(g), len(g[0])
    odw = [[False] * n for _ in range(m)]
    q = deque()
    for i in range(m):
        for j in range(n):
            if (i in (0, m - 1) or j in (0, n - 1)) and g[i][j] == "l":
                odw[i][j] = True
                q.append((i, j))
    while q:
        i, j = q.popleft()
        for a, b in ((i + 1, j), (i - 1, j), (i, j + 1), (i, j - 1)):
            if 0 <= a < m and 0 <= b < n and g[a][b] == "l" and not odw[a][b]:
                odw[a][b] = True
                q.append((a, b))
    return sum(g[i][j] == "l" and not odw[i][j] for i in range(m) for j in range(n))


def main():
    d = sys.stdin.read().split()
    m = int(d[0])
    print(rozwiazanie(d[2:2 + m]))


if __name__ == "__main__":
    main()
