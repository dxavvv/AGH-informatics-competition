#!/usr/bin/env python3
"""Zadanie 16: Działki (etap I, 2023/2024).

Maksymalna suma cen działek bez sąsiadujących (klasyczne DP).
"""
import sys


def rozwiazanie(c):
    bierz, pomin = 0, 0  # najlepszy zysk z / bez ostatniej działki
    for x in c:
        bierz, pomin = pomin + x, max(bierz, pomin)
    return max(bierz, pomin)


def main():
    d = list(map(int, sys.stdin.read().split()))
    print(rozwiazanie(d[1:1 + d[0]]))


if __name__ == "__main__":
    main()
