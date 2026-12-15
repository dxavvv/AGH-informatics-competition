#!/usr/bin/env python3
"""Zadanie 25: Połowienie elementów (etap I, 2020/2021).

Co najwyżej K operacji A[i] -> floor(A[i]/2), minimalna suma.
Zachłannie: zawsze dzielimy największy element (kopiec).
"""
import heapq
import sys


def rozwiazanie(a, k):
    kopiec = [-x for x in a]  # kopiec maksimum przez ujemne wartości
    heapq.heapify(kopiec)
    for _ in range(k):
        x = -kopiec[0]
        if x == 0:
            break
        heapq.heapreplace(kopiec, -(x // 2))
    return -sum(kopiec)


def main():
    d = list(map(int, sys.stdin.read().split()))
    n, k = d[0], d[1]
    print(rozwiazanie(d[2:2 + n], k))


if __name__ == "__main__":
    main()
