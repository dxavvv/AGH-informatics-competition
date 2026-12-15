# Zadanie 3: Pary
*Etap I, 2020/21*

## Treść

Element $A_i$ ma parę, jeśli istnieje element $A_j\ne A_i$ z przedziału $[A_i-K,A_i+K]$. Policzyć elementy mające parę ($N,K\le10^6$).

**Przykład:** `5 5 7 9 15 2 15`, $K=3\Rightarrow$ `5`.

## Pomysł i algorytm

Sortujemy unikalne wartości z krotnościami. Wartość $x$ ma parę wtedy i tylko wtedy, gdy jej sąsiad w posortowanej liście unikalnych wartości (poprzedni lub następny) różni się od niej o co najwyżej $K$. Sumujemy krotności takich wartości.

## Krok po kroku (przejście przez kod)

Element ma parę, gdy istnieje element o INNEJ wartości w [A-K, A+K].
Sortujemy unikalne wartości; wystarczy sprawdzić najbliższych sąsiadów.

### `rozwiazanie`

```python
def rozwiazanie(a, k):
    licznik = Counter(a)
    w = sorted(licznik)
    wynik = 0
    for i, x in enumerate(w):
        ma = (i > 0 and x - w[i - 1] <= k) or (i + 1 < len(w) and w[i + 1] - x <= k)
        if ma:
            wynik += licznik[x]
    return wynik
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(N\log N)$.

## Przykład

Wejście:
```
7 3
5 5 7 9 15 2 15
```
Wyjście:
```
5
```

## Pliki

- [`zad3.py`](zad3.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad3.cpp`](zad3.cpp) — rozwiązanie w C++17
- [`zad3.ipynb`](zad3.ipynb) — notebook z objaśnieniem krok po kroku
