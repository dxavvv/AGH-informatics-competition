#!/usr/bin/env python3
"""Zadanie 52: Rurociąg (etap III, 2022/2023).

Minimalna liczba rur o sumie długości S: DP typu plecak,
dp[s] = min liczba rur dająca sumę s (każdą rurę użyć co najwyżej raz).
"""
import sys


def rozwiazanie(rury, s):
    suma = sum(rury)
    if s > suma:
        return None
    INF = float("inf")
    dp = [INF] * (s + 1)
    dp[0] = 0
    for l in rury:
        for x in range(s, l - 1, -1):
            if dp[x - l] + 1 < dp[x]:
                dp[x] = dp[x - l] + 1
    return None if dp[s] == INF else dp[s]


def main():
    d = list(map(int, sys.stdin.read().split()))
    n = d[0]
    w = rozwiazanie(d[1:1 + n], d[1 + n])
    print("BRAK" if w is None else w)


if __name__ == "__main__":
    main()
