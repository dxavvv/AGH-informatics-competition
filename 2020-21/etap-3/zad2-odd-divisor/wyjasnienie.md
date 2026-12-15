# Zadanie 2: Odd Divisor
*Etap III, 2020/21*

## Treść

Niech $f(x)$ oznacza największy nieparzysty dzielnik $x$. Obliczyć $\sum_{x=1}^{N} f(x)$ dla $N\le 10^9$. Przykład: $7\to 21$.

## Pomysł i algorytm

Dla nieparzystych $f(x)=x$, dla parzystych $f(2y)=f(y)$. Suma nieparzystych $\le N$ to $m^2$, gdzie $m=\lceil N/2\rceil$. Stąd $S(N)=m^2+S(\lfloor N/2\rfloor)$.

## Krok po kroku (przejście przez kod)

f(x) = największy nieparzysty dzielnik x. Dla nieparzystych f(x) = x, dla
parzystych f(2y) = f(y). Stąd S(N) = (liczba nieparzystych <= N)^2 + S(N//2).

### `rozwiazanie`

```python
def rozwiazanie(n):
    suma = 0
    while n:
        m = (n + 1) // 2  # nieparzyste 1,3,...: suma = m^2
        suma += m * m
        n //= 2
    return suma
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(\log N)$.

## Przykład

Wejście:
```
7
```
Wyjście:
```
21
```

## Pliki

- [`zad2.py`](zad2.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad2.cpp`](zad2.cpp) — rozwiązanie w C++17
- [`zad2.ipynb`](zad2.ipynb) — notebook z objaśnieniem krok po kroku
