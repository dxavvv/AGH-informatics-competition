#!/usr/bin/env python3
"""Zadanie 07: Podział (etap I, 2025/2026).

Dzielimy ciąg cyfr na >= 2 kawałki; każdy kawałek to liczba pierwsza
(bez zer wiodących) o niepowtarzających się cyfrach. Minimalizujemy liczbę kawałków.
"""
import sys

NIESK = float("inf")


def pierwsza(n):
    """Deterministyczny test Millera-Rabina dla n < 3,3*10^24."""
    if n < 2:
        return False
    for p in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        if n % p == 0:
            return n == p
    d, s = n - 1, 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for a in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        x = pow(a, d, n)
        if x in (1, n - 1):
            continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True


def rozwiazanie(s):
    n = len(s)
    dp = [NIESK] * (n + 1)  # dp[i] = min kawałków dla prefiksu długości i
    dp[0] = 0
    for i in range(n):
        if dp[i] == NIESK or s[i] == "0":
            continue
        for j in range(i + 1, min(n, i + 10) + 1):
            kawalek = s[i:j]
            if len(set(kawalek)) < len(kawalek):
                break  # dalsze kawałki też mają powtórzenie
            if i == 0 and j == n:
                continue  # co najmniej dwa kawałki
            if pierwsza(int(kawalek)):
                dp[j] = min(dp[j], dp[i] + 1)
    return dp[n]


def main():
    s = sys.stdin.read().split()[0]
    w = rozwiazanie(s)
    print("BRAK" if w == NIESK else w)


if __name__ == "__main__":
    main()
