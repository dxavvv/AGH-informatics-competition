#!/usr/bin/env python3
"""Zadanie 48: Wyrażenie (etap III, 2023/2024).

Wyrażenie z liter A-Z, operatorów +, * (* ma wyższy priorytet, oba
lewostronne) i nawiasów. Wartość operatorów zależy od tego, czy argumenty
to samogłoski (AEIOUY) czy spółgłoski. Niepoprawne składniowo -> ERROR.
"""
import sys

SAM = set("AEIOUY")


def plus(a, b):
    if a in SAM and b in SAM:
        return min(a, b)
    if a in SAM:
        return a
    if b in SAM:
        return b
    return max(a, b)


def razy(a, b):
    if a in SAM and b in SAM:
        return max(a, b)
    if a in SAM:
        return b
    if b in SAM:
        return a
    return min(a, b)


class Blad(Exception):
    pass


def oblicz(s):
    poz = 0

    def wyrazenie():
        nonlocal poz
        w = skladnik()
        while poz < len(s) and s[poz] == "+":
            poz += 1
            w = plus(w, skladnik())
        return w

    def skladnik():
        nonlocal poz
        w = czynnik()
        while poz < len(s) and s[poz] == "*":
            poz += 1
            w = razy(w, czynnik())
        return w

    def czynnik():
        nonlocal poz
        if poz >= len(s):
            raise Blad
        c = s[poz]
        if c == "(":
            poz += 1
            w = wyrazenie()
            if poz >= len(s) or s[poz] != ")":
                raise Blad
            poz += 1
            return w
        if "A" <= c <= "Z":
            poz += 1
            return c
        raise Blad

    w = wyrazenie()
    if poz != len(s):
        raise Blad
    return w


def main():
    s = sys.stdin.read().strip()
    try:
        print(oblicz(s))
    except Blad:
        print("ERROR")


if __name__ == "__main__":
    main()
