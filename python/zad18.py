#!/usr/bin/env python3
"""Zadanie 18: Fibonacci (zadanie testowe, etap I, 2022/2023).

Czy N (<= 10^20) jest iloczynem dwóch różnych (co do pozycji) wyrazów
ciągu Fibonacciego 1, 1, 2, 3, 5, ...?
"""
import sys


def rozwiazanie(n):
    f = [1, 1]
    while f[-1] <= n:
        f.append(f[-1] + f[-2])
    return any(f[i] * f[j] == n for i in range(len(f)) for j in range(i + 1, len(f)))


def main():
    print("TAK" if rozwiazanie(int(sys.stdin.read().split()[0])) else "NIE")


if __name__ == "__main__":
    main()
