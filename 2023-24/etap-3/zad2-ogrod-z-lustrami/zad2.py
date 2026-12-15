#!/usr/bin/env python3
"""Zadanie 45: Ogród z lustrami (etap III, 2023/2024).

Ktoś przestawił jedno lustro (być może zmieniając jego kąt) i zerwał
widoczność między wejściami. Dla każdego lustra (kandydata do zabrania)
śledzimy promień od wejścia do przodu oraz od wyjścia wstecz; lustro
stawiamy w komórce odwiedzonej przez promień z przodu tak, by promień
skręcił w stan, z którego dochodzi się do wyjścia. Każdego kandydata
weryfikujemy pełną symulacją. Wyjście: komórka (wiersz kolumna) skąd
zabrać i dokąd położyć lustro.
"""
import sys

# kierunki: 0 = góra, 1 = prawo, 2 = dół, 3 = lewo
RUCH = {0: (-1, 0), 1: (0, 1), 2: (1, 0), 3: (0, -1)}
ODBICIE = {"/": {0: 1, 1: 0, 2: 3, 3: 2}, "\\": {0: 3, 3: 0, 1: 2, 2: 1}}


def sledz(n, lustra, r, c, d):
    """Lista stanów (r,c,d) = promień wchodzi w komórkę (r,c) kierunkiem d;
    zwraca też pozycję i kierunek po opuszczeniu planszy."""
    stany = []
    while 0 <= r < n and 0 <= c < n:
        stany.append((r, c, d))
        m = lustra.get((r, c))
        if m:
            d = ODBICIE[m][d]
        dr, dc = RUCH[d]
        r, c = r + dr, c + dc
    return stany, (r, c, d)


def dziala(n, lustra):
    _, (r, c, d) = sledz(n, lustra, 0, 0, 2)
    return (r, c, d) == (n, n - 1, 2)  # wychodzi dołem z (n-1, n-1)


def rozwiazanie(n, lustra):
    wszystkie = [(r, c) for r in range(n) for c in range(n)]
    rozwiazania = []
    for pruning in (True, False):
        for m in sorted(lustra):
            g = {k: v for k, v in lustra.items() if k != m}
            przod, _ = sledz(n, g, 0, 0, 2)
            dobre = set()
            if pruning:
                # stany "w przód", z których promień dochodzi do wyjścia
                wstecz, _ = sledz(n, g, n - 1, n - 1, 0)
                for r, c, din in wstecz:
                    dout = ODBICIE[g[(r, c)]][din] if (r, c) in g else din
                    dobre.add((r, c, (dout + 2) % 4))
            for r, c, d in przod:
                if (r, c) in g or (r, c) == m:
                    continue
                for o in "/\\":
                    if pruning:
                        nd = ODBICIE[o][d]
                        nr, nc = r + RUCH[nd][0], c + RUCH[nd][1]
                        if (nr, nc, nd) not in dobre and (nr, nc, nd) != (n, n - 1, 2):
                            continue
                    g2 = dict(g)
                    g2[(r, c)] = o
                    if dziala(n, g2):
                        rozwiazania.append((m, (r, c)))
        if rozwiazania:
            break
    return min(rozwiazania) if rozwiazania else None


def main():
    d = sys.stdin.read().split()
    n = int(d[0])
    lustra = {}
    for r in range(n):
        for c, ch in enumerate(d[1 + r]):
            if ch in "/\\":
                lustra[(r, c)] = ch
    w = rozwiazanie(n, lustra)
    if w is None:
        print("BRAK")
    else:
        print(*w[0])
        print(*w[1])


if __name__ == "__main__":
    main()
