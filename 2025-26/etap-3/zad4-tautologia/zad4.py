#!/usr/bin/env python3
"""Zadanie 39: Tautologia (etap III, 2025/2026).

Parser rekurencyjny wyrażeń logicznych (priorytety: ! > & > ^ > |, negacja
prawostronna, reszta lewostronna). Sprawdzamy wszystkie wartościowania
zmiennych A.. (pierwsze k liter alfabetu).
"""
import sys
from itertools import product


def parsuj(s):
    poz = 0

    def alt():
        nonlocal poz
        w = xor()
        while poz < len(s) and s[poz] == "|":
            poz += 1
            w = ("|", w, xor())
        return w

    def xor():
        nonlocal poz
        w = kon()
        while poz < len(s) and s[poz] == "^":
            poz += 1
            w = ("^", w, kon())
        return w

    def kon():
        nonlocal poz
        w = neg()
        while poz < len(s) and s[poz] == "&":
            poz += 1
            w = ("&", w, neg())
        return w

    def neg():
        nonlocal poz
        c = s[poz]
        if c == "!":
            poz += 1
            return ("!", neg())
        if c == "(":
            poz += 1
            w = alt()
            poz += 1  # ')'
            return w
        poz += 1
        return ("v", c)

    return alt()


def licz(w, wart):
    t = w[0]
    if t == "v":
        return wart[w[1]]
    if t == "!":
        return not licz(w[1], wart)
    a, b = licz(w[1], wart), licz(w[2], wart)
    return {"&": a and b, "|": a or b, "^": a != b}[t]


def tautologia(wyr):
    drzewo = parsuj(wyr)
    k = max(ord(c) for c in wyr if c.isalpha()) - ord("A") + 1
    zmienne = [chr(ord("A") + i) for i in range(k)]
    return all(licz(drzewo, dict(zip(zmienne, w))) for w in product([False, True], repeat=k))


def main():
    d = sys.stdin.read().split()
    for i in range(int(d[0])):
        print("TAK" if tautologia(d[1 + i]) else "NIE")


if __name__ == "__main__":
    main()
