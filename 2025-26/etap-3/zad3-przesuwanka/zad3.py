#!/usr/bin/env python3
"""Zadanie 38: Przesuwanka (etap III, 2025/2026).

Przeszukujemy wszystkie układy osiągalne w co najwyżej K ruchach (BFS po
warstwach, <= 3^10 stanów) i wybieramy największą pierwszą sumę czterech
środkowych klocków; brak -> 0.
"""
import sys

PIERWSZE = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53}
SRODEK = (5, 6, 9, 10)


def rozwiazanie(k, plansza):
    start = tuple(plansza)
    odwiedzone = {start}
    warstwa = [start]
    najlepsza = 0

    def ocen(st):
        s = sum(st[i] for i in SRODEK)
        return s if s in PIERWSZE else 0

    najlepsza = ocen(start)
    for _ in range(k):
        nowa = []
        for st in warstwa:
            z = st.index(0)
            r, c = divmod(z, 4)
            for dr, dc in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                nr, nc = r + dr, c + dc
                if 0 <= nr < 4 and 0 <= nc < 4:
                    p = nr * 4 + nc
                    l = list(st)
                    l[z], l[p] = l[p], 0
                    t = tuple(l)
                    if t not in odwiedzone:
                        odwiedzone.add(t)
                        nowa.append(t)
                        najlepsza = max(najlepsza, ocen(t))
        warstwa = nowa
    return najlepsza


def main():
    d = list(map(int, sys.stdin.read().split()))
    print(rozwiazanie(d[0], d[1:17]))


if __name__ == "__main__":
    main()
