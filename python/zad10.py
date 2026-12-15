#!/usr/bin/env python3
"""Zadanie 10: Square flips (etap I, 2024/2025).

Zachłannie od lewej: jeśli klocek i jest czarny, musimy odwrócić okno
[i, i+K). Stan odwróceń śledzimy tablicą różnicową. Jeśli okno nie mieści
się w ciągu -> -1.
"""
import sys


def rozwiazanie(n, k, s):
    koniec = [0] * (n + 1)  # koniec[i] = 1, gdy w i kończy się wpływ jednego odwrócenia
    aktywne = 0             # parzystość liczby odwróceń obejmujących bieżący klocek
    kroki = 0
    for i in range(n):
        aktywne ^= koniec[i]
        kolor_czarny = (s[i] == "b") ^ aktywne
        if kolor_czarny:
            if i + k > n:
                return -1
            kroki += 1
            aktywne ^= 1
            koniec[i + k] ^= 1
    return kroki


def main():
    d = sys.stdin.read().split()
    print(rozwiazanie(int(d[0]), int(d[1]), d[2]))


if __name__ == "__main__":
    main()
