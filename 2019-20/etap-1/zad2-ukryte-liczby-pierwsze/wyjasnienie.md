# Zadanie 2: Ukryte liczby pierwsze
*Etap I, 2019/20*

## Treść

Tablica $R\times C$ ($\le7$) cyfr. Wybieramy po jednej cyfrze z każdego wiersza i sklejamy je w liczbę (zera wiodące dozwolone). Policzyć różne liczby pierwsze, które można tak otrzymać.

## Pomysł i algorytm

Liczby mają co najwyżej 7 cyfr, więc sito Eratostenesa do $10^R$. Przeglądamy wszystkie $\le7^7=823543$ kombinacji (z unikalnych cyfr wierszy) i zliczamy różne liczby pierwsze (zbiór / tablica oznaczeń).

## Krok po kroku (przejście przez kod)

Z każdego wiersza wybieramy jedną cyfrę; sklejone cyfry (z możliwymi
zerami wiodącymi) tworzą liczbę. Liczymy różne liczby pierwsze.
Kombinacji jest co najwyżej 7^7 = 823543; sito do 10^R.

### `rozwiazanie`

```python
def rozwiazanie(wiersze):
    r = len(wiersze)
    gran = 10 ** r
    sito = bytearray([1]) * gran
    sito[0:2] = b"\x00\x00"
    for i in range(2, int(gran ** 0.5) + 1):
        if sito[i]:
            sito[i * i::i] = bytearray(len(range(i * i, gran, i)))
    liczby = set()
    for kombinacja in product(*[sorted(set(w)) for w in wiersze]):
        x = int("".join(kombinacja))
        if sito[x]:
            liczby.add(x)
    return len(liczby)
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(10^R\log\log+C^R)$.

## Przykład

Wejście:
```
3 4
5943
1728
3451
```
Wyjście:
```
11
```

## Pliki

- [`zad2.py`](zad2.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad2.cpp`](zad2.cpp) — rozwiązanie w C++17
- [`zad2.ipynb`](zad2.ipynb) — notebook z objaśnieniem krok po kroku
