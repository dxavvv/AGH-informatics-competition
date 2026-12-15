#!/usr/bin/env python3
"""Zadanie 54: Last Digit (etap III, 2020/2021).

Szukamy X takiego, że X + X//10 + X//100 + ... = S. Funkcja g(X) jest ściśle
rosnąca, więc stosujemy wyszukiwanie binarne w [1, S]; brak -> -1.
"""
import sys


def g(x):
    s = 0
    while x:
        s += x
        x //= 10
    return s


def rozwiazanie(s):
    lo, hi = 1, s
    while lo < hi:
        mid = (lo + hi) // 2
        if g(mid) >= s:
            hi = mid
        else:
            lo = mid + 1
    return lo if g(lo) == s else -1


def main():
    print(rozwiazanie(int(sys.stdin.read().split()[0])))


if __name__ == "__main__":
    main()
