#!/usr/bin/env python3
"""Zadanie 35: Wieże (etap I, 2019/2020).

Wieże w jednym wierszu/kolumnie są powiązane (graf spójnościowy, DSU na
wierszach i kolumnach). Spójną składową o k wieżach redukujemy do jednej
wieży w k-1 biciach. Z c składowych: M-c bić wewnątrz, potem łączenie c
wież stojących w osobnych wierszach i kolumnach kosztuje po 2 ruchy
(ustawienie + bicie) na każdą z c-1 wież. Razem M + c - 2.
"""
import sys


def rozwiazanie(n, wiezy):
    rodzic = list(range(2 * n))  # wiersze 0..n-1, kolumny n..2n-1

    def znajdz(x):
        while rodzic[x] != x:
            rodzic[x] = rodzic[rodzic[x]]
            x = rodzic[x]
        return x

    for r, c in wiezy:
        a, b = znajdz(r), znajdz(n + c)
        if a != b:
            rodzic[a] = b
    skladowe = {znajdz(r) for r, _ in wiezy}
    return len(wiezy) + len(skladowe) - 2


def main():
    d = list(map(int, sys.stdin.buffer.read().split()))
    n, m = d[0], d[1]
    wiezy = [(d[2 + 2 * i], d[3 + 2 * i]) for i in range(m)]
    print(rozwiazanie(n, wiezy))


if __name__ == "__main__":
    main()
