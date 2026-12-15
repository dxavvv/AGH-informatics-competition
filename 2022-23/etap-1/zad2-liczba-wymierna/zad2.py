#!/usr/bin/env python3
"""Zadanie 19: Liczba wymierna (etap I, 2022/2023).

"Ładne" rozwinięcie dziesiętne L/M: skończone (0.5), okresowe (0.1(23)),
lub całkowite (2). Dzielenie pisemne z zapamiętywaniem reszt.
"""
import sys


def rozwiazanie(l, m):
    calk, r = divmod(l, m)
    if r == 0:
        return str(calk)
    cyfry = []
    widziane = {}  # reszta -> pozycja pierwszej cyfry, którą z niej uzyskano
    while r and r not in widziane:
        widziane[r] = len(cyfry)
        r *= 10
        cyfry.append(str(r // m))
        r %= m
    if r == 0:
        return f"{calk}." + "".join(cyfry)
    p = widziane[r]
    return f"{calk}." + "".join(cyfry[:p]) + "(" + "".join(cyfry[p:]) + ")"


def main():
    d = sys.stdin.read().split()
    print(rozwiazanie(int(d[0]), int(d[1])))


if __name__ == "__main__":
    main()
