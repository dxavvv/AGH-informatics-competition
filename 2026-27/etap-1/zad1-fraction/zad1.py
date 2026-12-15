#!/usr/bin/env python3
"""Zadanie 01: Fraction (etap I, 2026/2027).

Szukamy najmniejszego ułamka A/B > L/M, którego rozwinięcie dziesiętne ma
dokładnie P cyfr przed okresem i okres o długości dokładnie Q.
"""
import sys
from math import gcd


def rozwiazanie(L, M, P, Q):
    # Każdy ułamek o preokresie P i okresie Q ma postać N / D,
    # gdzie D = 10^P * (10^Q - 1) (dla Q = 0: D = 10^P).
    R = 10 ** Q - 1 if Q > 0 else 1
    D = 10 ** P * R
    # Najmniejsze N, dla którego N/D > L/M (ściśle).
    N = L * D // M + 1
    while True:
        # Preokres dokładnie P <=> N niepodzielne przez 10 (gdy P > 0).
        if P > 0 and N % 10 == 0:
            N += 1
            continue
        if Q > 0:
            # Po skróceniu mianownik części okresowej to B = R / gcd(N, R).
            B = R // gcd(N, R)
            # B = 1 oznaczałoby ułamek skończony (okres 0).
            # Okres dokładnie Q <=> B nie dzieli 10^d - 1 dla właściwych d | Q.
            if B == 1 or any(Q % d == 0 and (10 ** d - 1) % B == 0
                             for d in range(1, Q)):
                N += 1
                continue
        g = gcd(N, D)
        return N // g, D // g


def main():
    dane = sys.stdin.read().split()
    L, M, P, Q = map(int, dane[:4])
    A, B = rozwiazanie(L, M, P, Q)
    print(A, B)


if __name__ == "__main__":
    main()
