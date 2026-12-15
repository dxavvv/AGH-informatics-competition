#!/usr/bin/env python3
"""Zadanie 06: Palindrom (etap I, 2025/2026).

Szukamy najdłuższego palindromu (długość >= 5), który występuje w tablicy
dokładnie dwa razy (poziomo, pionowo lub ukośnie).
"""
import sys
from collections import Counter

KIERUNKI = [(0, 1), (1, 0), (1, 1), (1, -1)]  # palindrom czytany wstecz = ten sam


def rozwiazanie(t):
    n = len(t)
    licznik = Counter()
    for dr, dc in KIERUNKI:
        for r in range(n):
            for c in range(n):
                # Dwa typy środków: nieparzysty (len=1) i parzysty (len=2).
                for dl in (1, 2):
                    if dl == 2:
                        r2, c2 = r + dr, c + dc
                        if not (0 <= r2 < n and 0 <= c2 < n) or t[r][c] != t[r2][c2]:
                            continue
                    # Rozszerzamy segment [koniec1 .. koniec2] symetrycznie.
                    r1, c1 = r, c
                    r2, c2 = r + dr * (dl - 1), c + dc * (dl - 1)
                    dlugosc = dl
                    s = t[r1][c1] if dl == 1 else t[r1][c1] + t[r2][c2]
                    while True:
                        if dlugosc >= 5:
                            licznik[s] += 1
                        r1 -= dr; c1 -= dc; r2 += dr; c2 += dc
                        if not (0 <= r1 < n and 0 <= c1 < n and 0 <= r2 < n and 0 <= c2 < n):
                            break
                        if t[r1][c1] != t[r2][c2]:
                            break
                        s = t[r1][c1] + s + t[r2][c2]
                        dlugosc += 2
    kandydaci = [s for s, k in licznik.items() if k == 2]
    return max(kandydaci, key=len) if kandydaci else ""


def main():
    dane = sys.stdin.read().split()
    n = int(dane[0])
    print(rozwiazanie(dane[1:1 + n]))


if __name__ == "__main__":
    main()
