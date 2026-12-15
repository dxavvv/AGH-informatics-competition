# Zadanie 1: Ostatnia niezerowa cyfra silni
*Etap III, 2018/19*

## Treść

Dla $0\le n<10^{10}$ podać ostatnią niezerową cyfrę $n!$. Przykład: $10\to 8$.

## Pomysł i algorytm

Niech $n!=10^b m$, $b=\sum_k\lfloor n/5^k\rfloor$. Dla $n\ge 2$ liczba $m$ jest parzysta, więc wystarczy znać $m \bmod 5$: $m\equiv H(n)\cdot 3^{b}\pmod 5$, gdzie $H(n)=(-1)^{\lfloor n/5\rfloor}(n \bmod 5)!\,H(\lfloor n/5\rfloor)$ (twierdzenie Wilsona). Cyfra to jedyna parzysta cyfra o tej reszcie mod 5.

## Krok po kroku (przejście przez kod)

n! = 10^b * m, b = v5(n!). Dla n >= 2 m jest parzyste, więc wystarczy m mod 5.
m mod 5 = H(n) * 3^b (3 = 2^{-1} mod 5), gdzie H(n) = (n!/5^b) mod 5 spełnia
H(n) = (-1)^{n//5} * (n mod 5)! * H(n//5). Cyfra = parzysta liczba o tej reszcie mod 5.

### `rozwiazanie`

```python
def rozwiazanie(n):
    if n < 2:
        return 1
    h, k = 1, n
    while k:
        h = h * SILNIA[k % 5] * (-1 if (k // 5) % 2 else 1) % 5
        k //= 5
    b, k = 0, n
    while k:
        k //= 5
        b += k
    r = h * pow(3, b, 5) % 5
    return r if r % 2 == 0 else r + 5
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(\log n)$.

## Przykład

Wejście:
```
10
```
Wyjście:
```
8
```

## Pliki

- [`zad1.py`](zad1.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad1.cpp`](zad1.cpp) — rozwiązanie w C++17
- [`zad1.ipynb`](zad1.ipynb) — notebook z objaśnieniem krok po kroku
