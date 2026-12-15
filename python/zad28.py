#!/usr/bin/env python3
"""Zadanie 28: Równanie A+B+C+D=E z iloczynami liczb pierwszych (etap I, 2020/2021).

q[i] = p[i] * p[i+D]. Tylko q[0] jest parzyste (pozostałe nieparzyste), a
E musi być nieparzyste (suma 4 liczb = E >= 4*q[0] > q[0]). Zatem wśród
A..D liczba wyrazów q[0] jest nieparzysta (1 lub 3):
  * trzy razy q[0] i jedno q[d]: sprawdzamy 3*q0 + q[d] in Q,
  * A = q0 oraz nieparzyste B<=C<=D: q[b]+q[c]+q[d] = q[e]-q0.
Drugi przypadek: łączenie "w środku" po c (b<=c<=d) ze słownikiem
sum Y(d,e) = q[e]-q0-q[d].
"""
import sys
from bisect import bisect_right


def pierwsze(ile):
    gran = 100000
    sito = bytearray([1]) * (gran + 1)
    sito[0:2] = b"\x00\x00"
    for i in range(2, int(gran ** 0.5) + 1):
        if sito[i]:
            sito[i * i::i] = bytearray(len(range(i * i, gran + 1, i)))
    p = [i for i in range(gran + 1) if sito[i]]
    assert len(p) >= ile
    return p[:ile]


def rozwiazanie(n, d):
    p = pierwsze(n + d)
    q = [p[i] * p[i + d] for i in range(n)]
    zbior = set(q)
    q0 = q[0]
    wynik = sum(1 for x in q if 3 * q0 + x in zbior)
    y = {}
    for c in range(n - 1, 0, -1):
        # dodaj sumy Y dla d = c: q[e]-q0-q[c], tylko takie, które mogą się
        # zgadzać z q[b]+q[c] <= 2*q[c]
        gorna = 3 * q[c] + q0
        for e in range(bisect_right(q, q0 + q[c]), bisect_right(q, gorna)):
            v = q[e] - q0 - q[c]
            y[v] = y.get(v, 0) + 1
        for b in range(1, c + 1):
            s = q[b] + q[c]
            if s in y:
                wynik += y[s]
    return wynik


def main():
    d = sys.stdin.read().split()
    print(rozwiazanie(int(d[0]), int(d[1])))


if __name__ == "__main__":
    main()
