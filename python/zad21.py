#!/usr/bin/env python3
"""Zadanie 21: Labirynt (etap I, 2022/2023).

Z (0,0) do (n-1,n-1), ruchy tylko Góra/Prawo/Dół, bez powrotu na odwiedzone
komnaty. Maksymalizujemy liczbę odwiedzonych komnat (bez startowej).
W każdej kolumnie przechodzimy ciągły pionowy odcinek, potem idziemy w prawo.
"""
import sys

MINUS = float("-inf")


def rozwiazanie(plan):
    n = len(plan)
    wolne = lambda r, c: plan[r][c] == "."
    # f[r] = maks. liczba ruchów, by wejść do kolumny c w wierszu r
    f = [MINUS] * n
    f[0] = 0
    for c in range(n):
        g = [MINUS] * n
        for r in range(n):
            if f[r] == MINUS or not wolne(r, c):
                continue
            # pionowy przejazd z r do r2 po wolnych polach
            for kierunek in (1, -1):
                r2 = r
                while 0 <= r2 < n and wolne(r2, c):
                    koszt = f[r] + abs(r2 - r)
                    if c == n - 1:
                        if r2 == n - 1:
                            g[r2] = max(g[r2], koszt)
                    elif wolne(r2, c + 1):
                        g[r2] = max(g[r2], koszt + 1)  # +1: wejście w prawo
                    r2 += kierunek
        f = g
    return f[n - 1]


def main():
    d = sys.stdin.read().split()
    n = int(d[0])
    w = rozwiazanie(d[1:1 + n])
    print("BRAK" if w == MINUS else int(w))


if __name__ == "__main__":
    main()
