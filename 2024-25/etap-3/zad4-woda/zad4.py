#!/usr/bin/env python3
"""Zadanie 43: Woda (etap III, 2024/2025).

Pojemniki C1 > C2 > ... ; pierwszy pełny. Przelewanie z i do j: ilość
min(zawartość i, wolne miejsce w j). Chcemy dokładnie 1 litr w jakimś
pojemniku, minimalizując sumę przelanych litrów, w co najwyżej 8 przelaniach.
Po kolejnych "warstwach" (liczba przelań) utrzymujemy najmniejszy koszt
dojścia do każdego stanu.
"""
import sys

MAKS_PRZELAN = 8


def rozwiazanie(c):
    n = len(c)
    start = tuple([c[0]] + [0] * (n - 1))
    najlepsze = {start: 0}  # stan -> min koszt przy <= m przelaniach
    for _ in range(MAKS_PRZELAN):
        nowe = dict(najlepsze)
        for st, koszt in najlepsze.items():
            for i in range(n):
                if st[i] == 0:
                    continue
                for j in range(n):
                    if i == j:
                        continue
                    ile = min(st[i], c[j] - st[j])
                    if ile <= 0:
                        continue
                    l = list(st)
                    l[i] -= ile
                    l[j] += ile
                    t = tuple(l)
                    nk = koszt + ile
                    if nk < nowe.get(t, 1 << 60):
                        nowe[t] = nk
        najlepsze = nowe
    koszty = [k for st, k in najlepsze.items() if 1 in st]
    return min(koszty) if koszty else None


def main():
    d = list(map(int, sys.stdin.read().split()))
    w = rozwiazanie(d[1:1 + d[0]])
    print("BRAK" if w is None else w)


if __name__ == "__main__":
    main()
