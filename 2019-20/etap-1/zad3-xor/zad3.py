#!/usr/bin/env python3
"""Zadanie 32: XOR (etap I, 2019/2020).

x[i] = S xor a[i], gdzie S = xor wszystkich a. Bity są niezależne:
dla każdego bitu wybieramy bit S (0/1) minimalizujący liczbę jedynek.
Znane a[i] = S xor x[i]; nieznane (x[i] = -1) dobieramy tak, by xor
wszystkich bitów = bit S (co najwyżej jedna dodatkowa jedynka).
"""
import sys


def rozwiazanie(x):
    n = len(x)
    znane = [v for v in x if v != -1]
    nieznane = n - len(znane)
    suma = 0
    for b in range(30):
        najlepsza = None
        for s in (0, 1):
            jedynki = sum(((v >> b) & 1) ^ s for v in znane)
            t = jedynki % 2
            if nieznane:
                koszt = jedynki + (s ^ t)  # dodatkowa jedynka w nieznanym
            elif t == s:
                koszt = jedynki
            else:
                continue  # niemożliwe
            if najlepsza is None or koszt < najlepsza:
                najlepsza = koszt
        if najlepsza is None:
            return -1
        suma += najlepsza << b
    return suma


def main():
    d = list(map(int, sys.stdin.read().split()))
    print(rozwiazanie(d[1:1 + d[0]]))


if __name__ == "__main__":
    main()
