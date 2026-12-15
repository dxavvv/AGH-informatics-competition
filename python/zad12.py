#!/usr/bin/env python3
"""Zadanie 12: Maximal dot product (etap I, 2024/2025).

dp[i][j] = maks. iloczyn skalarny niepustych równolicznych podciągów
a[:i] i b[:j]. Para (a_i, b_j) może zaczynać nowy podciąg albo
rozszerzać poprzedni (tylko gdy ten ma dodatni wkład).
"""
import sys

MINUS_NIESK = float("-inf")


def rozwiazanie(a, b):
    n, m = len(a), len(b)
    dp = [[MINUS_NIESK] * (m + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        for j in range(1, m + 1):
            iloczyn = a[i - 1] * b[j - 1]
            dp[i][j] = max(dp[i - 1][j], dp[i][j - 1],
                           iloczyn + max(0, dp[i - 1][j - 1]))
    return dp[n][m]


def main():
    d = list(map(int, sys.stdin.read().split()))
    n1, n2 = d[0], d[1]
    print(rozwiazanie(d[2:2 + n1], d[2 + n1:2 + n1 + n2]))


if __name__ == "__main__":
    main()
