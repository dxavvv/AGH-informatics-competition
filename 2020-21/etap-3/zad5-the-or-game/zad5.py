#!/usr/bin/env python3
"""Zadanie 58: The OR Game (etap III, 2020/2021).

G jest osiągalne wtedy i tylko wtedy, gdy alternatywa wszystkich elementów
będących podmaskami G (t & ~G == 0) daje G. Żeby to zepsuć, wystarczy usunąć
wszystkie takie elementy zawierające jakiś bit G; wybieramy bit minimalizujący
liczbę usuwanych elementów (0, jeśli któryś bit nie jest pokryty).
"""
import sys


def rozwiazanie(g, t):
    uzyteczne = [x for x in t if x & ~g == 0]
    bity = [b for b in range(g.bit_length()) if g >> b & 1]
    return min(sum(1 for x in uzyteczne if x >> b & 1) for b in bity)


def main():
    d = list(map(int, sys.stdin.read().split()))
    n, g = d[0], d[1]
    print(rozwiazanie(g, d[2:2 + n]))


if __name__ == "__main__":
    main()
