#!/usr/bin/env python3
"""Zadanie 64: Dekompresja (etap III, 2018/2019).

Kompresja: [DX] = D powtórzeń X (D to cyfra, X może zawierać zagnieżdżone [..]).
Rekurencyjny parser.
"""
import sys


def dekompresuj(s):
    poz = 0

    def sekwencja():
        nonlocal poz
        wynik = []
        while poz < len(s) and s[poz] != "]":
            if s[poz] == "[":
                poz += 1
                d = int(s[poz])
                poz += 1
                wynik.append(sekwencja() * d)
                poz += 1  # ']'
            else:
                wynik.append(s[poz])
                poz += 1
        return "".join(wynik)

    return sekwencja()


def main():
    print(dekompresuj(sys.stdin.read().split()[0]))


if __name__ == "__main__":
    main()
