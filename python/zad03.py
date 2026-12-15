#!/usr/bin/env python3
"""Zadanie 03: Binary sequences (etap I, 2026/2027).

Układamy zapisy binarne liczb (z przesunięciami) tak, by żadna pozycja nie
zawierała więcej niż jednej jedynki. Szukamy minimalnej długości tablicy;
jeśli przekracza 64 -> BRAK.
"""
import sys

MAKS = 64


def rozwiazanie(liczby):
    ciagi = []  # (liczba, długość, maska jedynek; bit i <-> i-ty znak zapisu)
    for x in liczby:
        s = bin(x)[2:]
        maska = sum(1 << i for i, c in enumerate(s) if c == "1")
        ciagi.append((x, len(s), maska))
    jedynki = sum(bin(m).count("1") for _, _, m in ciagi)
    if jedynki > MAKS:
        return None  # każda jedynka zajmuje osobną komórkę
    # Najpierw ciągi z największą liczbą jedynek (najbardziej ograniczające).
    ciagi.sort(key=lambda c: (-bin(c[2]).count("1"), -c[1], c[0]))
    dolne = max(jedynki, max(d for _, d, _ in ciagi))

    for dlugosc in range(dolne, MAKS + 1):
        porazki = set()

        def szukaj(i, zajete, start):
            """Czy da się ułożyć ciągi i, i+1, ... w tablicy długości dlugosc."""
            if i == len(ciagi):
                return True
            klucz = (i, zajete, start)
            if klucz in porazki:
                return False
            x, d, m = ciagi[i]
            # Identyczne liczby układamy w rosnących przesunięciach (bez symetrii).
            od = start if i > 0 and ciagi[i - 1][0] == x else 0
            for p in range(od, dlugosc - d + 1):
                if not (zajete & (m << p)):
                    nowy_start = p + 1
                    if szukaj(i + 1, zajete | (m << p), nowy_start):
                        return True
            porazki.add(klucz)
            return False

        if szukaj(0, 0, 0):
            return dlugosc
    return None


def main():
    dane = list(map(int, sys.stdin.read().split()))
    n = dane[0]
    wynik = rozwiazanie(dane[1:1 + n])
    print("BRAK" if wynik is None else wynik)


if __name__ == "__main__":
    main()
