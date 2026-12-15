#!/usr/bin/env python3
"""Zadanie 34: Podział studentów (etap I, 2019/2020).

Czy da się podzielić N studentów na dwie równoliczne grupy o równych sumach?
Potrzebny podzbiór N/2 elementów o sumie S/2. DP po liczbie elementów:
dp[k] = bitmaska osiągalnych sum przy użyciu k elementów.
"""
import sys


def rozwiazanie(w):
    n, s = len(w), sum(w)
    if n % 2 or s % 2:
        return False
    k = n // 2
    dp = [0] * (k + 1)
    dp[0] = 1
    for x in w:
        for j in range(min(k - 1, n), -1, -1):
            dp[j + 1] |= dp[j] << x
    return bool(dp[k] >> (s // 2) & 1)


def main():
    d = list(map(int, sys.stdin.read().split()))
    print("TAK" if rozwiazanie(d[1:1 + d[0]]) else "NIE")


if __name__ == "__main__":
    main()
