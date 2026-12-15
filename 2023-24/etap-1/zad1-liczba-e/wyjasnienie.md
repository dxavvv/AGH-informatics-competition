# Zadanie 1: Liczba e
*Etap I, 2023/24*

## Treść

Liczba $e=\sum_{k\ge0}1/k!$. Wyznaczyć $e$ z dokładnością $N$ miejsc po przecinku ($3\le N\le10000$) i wypisać sumę wszystkich cyfr.

**Przykład:** $N=4$: $2,7182$ $\Rightarrow$ `20` (cyfry są obcięte, nie zaokrąglone).

## Pomysł i algorytm

Arytmetyka stałoprzecinkowa na liczbach wielocyfrowych: składnik $t_0=1$, $t_k=t_{k-1}/k$ (dzielenie przez małą liczbę), suma składników do wyzerowania się. Liczymy z kilkoma cyframi zapasowymi (błąd obcięcia), po czym obcinamy do $N$ cyfr. W Pythonie wystarczą duże liczby całkowite (z wyłączonym limitem długości konwersji do napisu), w C++ tablica cyfr dziesiętnych.

## Krok po kroku (przejście przez kod)

Liczymy e = sum 1/k! arytmetyką stałoprzecinkową na dużych liczbach
całkowitych, ucinamy do N miejsc po przecinku i sumujemy cyfry.

### `rozwiazanie`

```python
def rozwiazanie(n):
    zapas = 30  # dodatkowe cyfry chroniące przed błędem zaokrągleń
    jeden = 10 ** (n + zapas)
    suma, skladnik, k = 0, jeden, 0
    while skladnik:
        suma += skladnik
        k += 1
        skladnik //= k
    obciety = suma // 10 ** zapas  # e * 10^N (obcięte, bez zaokrąglania)
    return sum(map(int, str(obciety)))
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Liczba składników $K\approx3300$, każdy krok $O(N)$: łącznie $O(KN)$.

## Przykład

Wejście:
```
4
```
Wyjście:
```
20
```

## Pliki

- [`zad1.py`](zad1.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad1.cpp`](zad1.cpp) — rozwiązanie w C++17
- [`zad1.ipynb`](zad1.ipynb) — notebook z objaśnieniem krok po kroku
