#!/usr/bin/env python3
"""Zadanie 63: Kolejne jedynki (etap III, 2018/2019).

Najmniejsze m >= n mające w zapisie binarnym k kolejnych jedynek. Jeśli n już
je ma, m = n. W przeciwnym razie dla każdej pozycji p serii: ustawiamy bity
p..p+k-1 na 1 i zerujemy niższe bity; bierzemy najmniejszy wynik.
"""
import sys


def ma_serie(n, k):
    return "1" * k in bin(n)[2:]


def rozwiazanie(n, k):
    if ma_serie(n, k):
        return n
    maska0 = (1 << k) - 1
    najlepsze = None
    for p in range(0, n.bit_length() + k + 1):
        kand = ((n | (maska0 << p)) >> p) << p
        if kand >= n and (najlepsze is None or kand < najlepsze):
            najlepsze = kand
    return najlepsze


def main():
    d = sys.stdin.read().split()
    print(rozwiazanie(int(d[0]), int(d[1])))


if __name__ == "__main__":
    main()
