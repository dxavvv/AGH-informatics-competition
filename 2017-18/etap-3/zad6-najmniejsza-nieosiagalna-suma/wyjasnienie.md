# Zadanie 6: Najmniejsza nieosiągalna suma
*Etap III, 2017/18*

## Treść

Dane $N\le 20$ liczb $S_i\le 10^5$. Znaleźć najmniejszą dodatnią liczbę całkowitą, której nie da się uzyskać jako sumy podzbioru. Przykład: $(5,1,2)\to 4$.

## Pomysł i algorytm

Sortujemy rosnąco i trzymamy $cur$: wszystkie liczby $1..cur-1$ są osiągalne. Dla kolejnego $x\le cur$ osiągalne stają się $1..cur+x-1$ (czyli $cur\mathrel{+}=x$); gdy $x>cur$, wynikiem jest $cur$.

## Krok po kroku (przejście przez kod)

Najmniejsza dodatnia liczba, której nie da się uzyskać jako suma podzbioru.
Sortujemy; jeśli osiągalne są wszystkie 1..cur-1 i kolejny x <= cur,
to osiągalne są 1..cur+x-1. Wejście: N, potem N liczb.

### `rozwiazanie`

```python
def rozwiazanie(s):
    cur = 1
    for x in sorted(s):
        if x > cur:
            break
        cur += x
    return cur
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(N\log N)$.

## Przykład

Wejście:
```
3
5 1 2
```
Wyjście:
```
4
```

## Uwagi

Wejście: N, potem liczby S_i.

## Pliki

- [`zad6.py`](zad6.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad6.cpp`](zad6.cpp) — rozwiązanie w C++17
- [`zad6.ipynb`](zad6.ipynb) — notebook z objaśnieniem krok po kroku
