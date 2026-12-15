#!/usr/bin/env python3
"""Zadanie 56: Największy substring (etap III, 2020/2021).

Leksykograficznie największy podciąg (z usunięciem znaków) składa się z tych
znaków, które są >= wszystkich znaków na prawo od nich. Idziemy od prawej.
"""
import sys


def rozwiazanie(s):
    wynik = []
    najw = ""
    for c in reversed(s):
        if c >= najw:
            wynik.append(c)
            najw = c
    return "".join(reversed(wynik))


def main():
    print(rozwiazanie(sys.stdin.read().split()[0]))


if __name__ == "__main__":
    main()
