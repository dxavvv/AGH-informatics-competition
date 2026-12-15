# Zadanie 3: Cyfry pierwiastka
*Etap III, 2018/19*

## Treść

Obliczyć sumę $n$ pierwszych cyfr po przecinku liczby $\sqrt m$, $m\le 10^8$, $n<100$. Przykład: $m=2,n=4\to 11$ (cyfry 4142).

## Pomysł i algorytm

Obliczamy $\lfloor\sqrt{m\cdot 10^{2n}}\rfloor$ liczbami wielocyfrowymi; ostatnie $n$ cyfr wyniku to szukane cyfry. W Pythonie: `math.isqrt`; w C++: pierwiastek „szkolny” cyfra po cyfrze.

## Krok po kroku (przejście przez kod)

Suma n kolejnych cyfr po przecinku liczby sqrt(m): isqrt(m * 10^(2n)) daje
sqrt(m) * 10^n obcięte do całości; jego ostatnie n cyfr to cyfry po przecinku.

### `rozwiazanie`

```python
def rozwiazanie(m, n):
    w = isqrt(m * 10 ** (2 * n))
    cyfry = str(w).zfill(n)[-n:]
    return sum(map(int, cyfry))
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(n^2)$ operacji na cyfrach (C++), $O(n^2)$ (Python).

## Przykład

Wejście:
```
2 4
```
Wyjście:
```
11
```

## Pliki

- [`zad3.py`](zad3.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad3.cpp`](zad3.cpp) — rozwiązanie w C++17
- [`zad3.ipynb`](zad3.ipynb) — notebook z objaśnieniem krok po kroku
