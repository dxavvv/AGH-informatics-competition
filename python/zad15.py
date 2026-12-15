#!/usr/bin/env python3
"""Zadanie 15: Słowo (etap I, 2023/2024).

Liczba podziałów słowa na >= 2 kawałki, z których każdy ma samogłoskę.
Samogłoski: a, e, i, o, u, y (jak w języku polskim).
"""
import sys

SAMOGLOSKI = set("aeiouy")


def rozwiazanie(s):
    n = len(s)
    f = [0] * (n + 1)  # f[i] = liczba podziałów prefiksu długości i
    f[0] = 1
    for i in range(1, n + 1):
        for j in range(i):
            if any(c in SAMOGLOSKI for c in s[j:i]):
                f[i] += f[j]
    return f[n] - 1  # odejmujemy "podział" na jeden kawałek


def main():
    print(rozwiazanie(sys.stdin.read().split()[0]))


if __name__ == "__main__":
    main()
