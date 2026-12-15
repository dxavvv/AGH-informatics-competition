# Zadanie 5: Kolejne jedynki
*Etap III, 2018/19*

## Treść

Dla $n\le 2^{50}-1$ i $k\le 50$ znaleźć najmniejsze $m\ge n$, które w zapisie binarnym ma co najmniej $k$ kolejnych jedynek. Przykład: $5,2\to 6$.

## Pomysł i algorytm

Jeśli $n$ już ma serię $k$ jedynek, wynik to $n$. W przeciwnym razie dla każdej pozycji $p$ ustawiamy bity $p..p+k-1$ na 1 i zerujemy niższe bity; spośród kandydatów $\ge n$ bierzemy minimum.

## Krok po kroku (przejście przez kod)

Najmniejsze m >= n mające w zapisie binarnym k kolejnych jedynek. Jeśli n już
je ma, m = n. W przeciwnym razie dla każdej pozycji p serii: ustawiamy bity
p..p+k-1 na 1 i zerujemy niższe bity; bierzemy najmniejszy wynik.

### `ma_serie`

```python
def ma_serie(n, k):
    return "1" * k in bin(n)[2:]
```


### `rozwiazanie`

```python
def rozwiazanie(n, k):
    if ma_serie(n, k):
        return n
    maska0 = (1 << k) - 1
    najlepsze = None
    for p in range(0, n.bit_length() + k + 1):
        kand = ((n | (maska0 << p)) >> p) << p
        if kand >= n and (najlepsze is None or kand < najlepsze):
            najlepsze = kand
    return najlepsze
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(\log n)$.

## Przykład

Wejście:
```
5 2
```
Wyjście:
```
6
```

## Pliki

- [`zad5.py`](zad5.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad5.cpp`](zad5.cpp) — rozwiązanie w C++17
- [`zad5.ipynb`](zad5.ipynb) — notebook z objaśnieniem krok po kroku
