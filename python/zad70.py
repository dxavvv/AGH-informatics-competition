#!/usr/bin/env python3
"""Zadanie 70: Najmniejsza nieosiągalna suma (etap III, 2017/2018).

Najmniejsza dodatnia liczba, której nie da się uzyskać jako suma podzbioru.
Sortujemy; jeśli osiągalne są wszystkie 1..cur-1 i kolejny x <= cur,
to osiągalne są 1..cur+x-1. Wejście: N, potem N liczb.
"""
import sys


def rozwiazanie(s):
    cur = 1
    for x in sorted(s):
        if x > cur:
            break
        cur += x
    return cur


def main():
    d = list(map(int, sys.stdin.read().split()))
    print(rozwiazanie(d[1:1 + d[0]]))


if __name__ == "__main__":
    main()
