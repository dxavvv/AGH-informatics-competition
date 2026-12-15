#!/usr/bin/env python3
"""Zadanie 27: Jednokwadratowe liczby pierwsze (etap I, 2020/2021).

K-ta liczba z [L,U], która jest pierwsza i "jednokwadratowa" (szczęśliwa:
iteracja sumy kwadratów cyfr dochodzi do 1). Sito segmentowe + tablica
sum kwadratów cyfr dla 3-cyfrowych bloków. Dla dużych zakresów wolne
(czysty Python) – wersja C++ jest szybka.
"""
import sys
from itertools import compress

SEGMENT = 1 << 22


def main():
    l, u, k = map(int, sys.stdin.read().split())
    # sk3[x] = suma kwadratów cyfr x (z zerami wiodącymi) dla x < 1000
    sk3 = [sum(int(c) ** 2 for c in f"{x:03d}") for x in range(1000)]
    # szczęśliwość dla wartości <= 3*243 (suma kwadratów cyfr liczby <= 10^9 to <= 729)
    szczesliwa = [False] * 1000
    for x in range(1, 1000):
        y, odw = x, set()
        while y != 1 and y not in odw:
            odw.add(y)
            y = sk3[y // 1000 % 1000] + sk3[y // 1 % 1000] if y >= 1000 else sk3[y]
        szczesliwa[x] = (y == 1)
    # liczby pierwsze do sqrt(U)
    r = int(u ** 0.5) + 1
    male = bytearray([1]) * (r + 1)
    male[0:2] = b"\x00\x00"
    for i in range(2, int(r ** 0.5) + 1):
        if male[i]:
            male[i * i::i] = bytearray(len(range(i * i, r + 1, i)))
    pierwsze = [i for i in range(2, r + 1) if male[i]]

    licznik = 0
    lo = l
    while lo <= u:
        hi = min(u, lo + SEGMENT - 1)
        seg = bytearray([1]) * (hi - lo + 1)
        for p in pierwsze:
            if p * p > hi:
                break
            start = max(p * p, (lo + p - 1) // p * p)
            seg[start - lo::p] = bytearray(len(range(start, hi + 1, p)))
        if lo <= 1:
            for x in range(lo, min(hi, 1) + 1):
                seg[x - lo] = 0
        for x in compress(range(lo, hi + 1), seg):
            s = sk3[x % 1000] + sk3[x // 1000 % 1000] + sk3[x // 1000000]
            if szczesliwa[s] or x == 1:
                licznik += 1
                if licznik == k:
                    print(x)
                    return
        lo = hi + 1
    print(-1)


if __name__ == "__main__":
    main()
