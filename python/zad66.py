#!/usr/bin/env python3
"""Zadanie 66: Fibonacci – sumy fragmentów (etap III, 2017/2018).

f0 = f1 = 1. Szukamy najmniejszej liczby > N, która nie jest sumą spójnego
fragmentu ciągu. Generujemy wszystkie takie sumy do limitu L (kilkadziesiąt
wyrazów), a jeśli w (N, L] brak luki, podwajamy L.
"""
import sys


def rozwiazanie(n):
    limit = 2 * n + 100
    while True:
        fib = [1, 1]
        while fib[-1] <= limit:
            fib.append(fib[-1] + fib[-2])
        sumy = set()
        for i in range(len(fib)):
            s = 0
            for j in range(i, len(fib)):
                s += fib[j]
                if s > limit:
                    break
                sumy.add(s)
        for x in range(n + 1, limit + 1):
            if x not in sumy:
                return x
        limit *= 2


def main():
    print(rozwiazanie(int(sys.stdin.read().split()[0])))


if __name__ == "__main__":
    main()
