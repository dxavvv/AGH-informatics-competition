#!/usr/bin/env python3
"""Zadanie 57: Ring (etap III, 2020/2021).

String t = s s s ...; wybieramy przesunięcie o i pierwszy krok p < n.
Wynik: t[o], t[o+p], ..., t[o+(n-1)p]; indeksy mod n (okres n). Przeglądamy
wszystkie (o, p) i bierzemy najmniejszy leksykograficznie napis.
"""
import sys


def pierwsza(p):
    return p > 1 and all(p % d for d in range(2, int(p ** 0.5) + 1))


def rozwiazanie(s):
    n = len(s)
    kroki = [p for p in range(2, n) if pierwsza(p)]
    return min("".join(s[(o + i * p) % n] for i in range(n)) for o in range(n) for p in kroki)


def main():
    print(rozwiazanie(sys.stdin.read().split()[0]))


if __name__ == "__main__":
    main()
