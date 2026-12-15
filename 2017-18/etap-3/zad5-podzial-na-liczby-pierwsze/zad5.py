#!/usr/bin/env python3
"""Zadanie 69: Podział na liczby pierwsze (etap III, 2017/2018).

Tnie się napis binarny na kawałki będące zapisami liczb pierwszych (bez zer
wiodących, długość <= 32) tworzące ciąg ściśle rosnący. dp[i][L] = liczba
podziałów prefiksu kończącego się kawałkiem s[i:i+L]; przejście do kolejnego
kawałka o większej wartości. Pierwszość: Miller–Rabin dla 32 bitów.
"""
import sys

MAXL = 32


def pierwsza(n):
    if n < 2:
        return False
    for p in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        if n % p == 0:
            return n == p
    d, s = n - 1, 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for a in (2, 3, 5, 7):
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
    # kawalki[i] = lista (dlugosc, wartosc) dla pierwszych kawalkow od pozycji i
    kaw = [[] for _ in range(n)]
    for i in range(n):
        if s[i] == "1":
            for l in range(1, min(MAXL, n - i) + 1):
                v = int(s[i:i + l], 2)
                if pierwsza(v):
                    kaw[i].append((l, v))
    # dp[(i, l)] -> liczba sposobow, gdzie ostatni kawalek to s[i:i+l]
    dp = [dict() for _ in range(n + 1)]
    for l, v in kaw[0]:
        dp[l][(0, v)] = 1  # klucz: (poczatek, wartosc); indeks = koniec
    wynik = 0
    for koniec in range(1, n + 1):
        for (_, v), ile in dp[koniec].items():
            if koniec == n:
                wynik += ile
                continue
            for l, w in kaw[koniec]:
                if w > v:
                    dp[koniec + l][(koniec, w)] = dp[koniec + l].get((koniec, w), 0) + ile
    return wynik


def main():
    print(rozwiazanie(sys.stdin.read().split()[0]))


if __name__ == "__main__":
    main()
