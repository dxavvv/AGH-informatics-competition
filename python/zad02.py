#!/usr/bin/env python3
"""Zadanie 02: Lamps (etap I, 2026/2027).

Wyłączamy część latarni (nie więcej niż dwie kolejne), maksymalizując
oszczędność mocy. Moc latarni = 256 - liczba uszkodzonych diod.
"""
import sys

MINUS_NIESKONCZONOSC = float("-inf")


def rozwiazanie(uszkodzone):
    # dp[j] = maks. oszczędność, gdy na końcu jest j kolejnych wyłączonych lamp.
    dp = [0, MINUS_NIESKONCZONOSC, MINUS_NIESKONCZONOSC]
    for u in uszkodzone:
        moc = 256 - u
        dp = [
            max(dp),            # lampa włączona -> seria wyłączonych się zeruje
            dp[0] + moc,        # wyłączona, poprzednia włączona
            dp[1] + moc,        # wyłączona, poprzednia też wyłączona
        ]
    return max(dp)


def main():
    dane = list(map(int, sys.stdin.read().split()))
    n = dane[0]
    print(rozwiazanie(dane[1:1 + n]))


if __name__ == "__main__":
    main()
