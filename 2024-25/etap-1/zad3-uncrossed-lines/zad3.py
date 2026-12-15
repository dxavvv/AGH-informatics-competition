#!/usr/bin/env python3
"""Zadanie 11: Uncrossed lines (etap I, 2024/2025).

Maksymalna liczba nieprzecinających się odcinków = długość najdłuższego
wspólnego podciągu (LCS), programowanie dynamiczne.
"""
import sys


def rozwiazanie(a, b):
    dp = [0] * (len(b) + 1)  # dp[j] = LCS prefiksu a (dotąd) i b[:j]
    for x in a:
        poprz = 0  # dp[i-1][j-1]
        for j in range(1, len(b) + 1):
            tmp = dp[j]
            dp[j] = poprz + 1 if x == b[j - 1] else max(dp[j], dp[j - 1])
            poprz = tmp
    return dp[len(b)]


def main():
    d = list(map(int, sys.stdin.read().split()))
    n1, n2 = d[0], d[1]
    print(rozwiazanie(d[2:2 + n1], d[2 + n1:2 + n1 + n2]))


if __name__ == "__main__":
    main()
