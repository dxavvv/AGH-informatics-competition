#!/usr/bin/env python3
"""Zadanie 13: Liczba e (etap I, 2023/2024).

Liczymy e = sum 1/k! arytmetyką stałoprzecinkową na dużych liczbach
całkowitych, ucinamy do N miejsc po przecinku i sumujemy cyfry.
"""
import sys

if hasattr(sys, "set_int_max_str_digits"):
    sys.set_int_max_str_digits(0)  # N do 10000 cyfr


def rozwiazanie(n):
    zapas = 30  # dodatkowe cyfry chroniące przed błędem zaokrągleń
    jeden = 10 ** (n + zapas)
    suma, skladnik, k = 0, jeden, 0
    while skladnik:
        suma += skladnik
        k += 1
        skladnik //= k
    obciety = suma // 10 ** zapas  # e * 10^N (obcięte, bez zaokrąglania)
    return sum(map(int, str(obciety)))


def main():
    print(rozwiazanie(int(sys.stdin.read().split()[0])))


if __name__ == "__main__":
    main()
