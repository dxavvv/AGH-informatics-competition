# Zadanie 2: Połowienie
*Etap I, 2020/21*

## Treść

Tablica $A$ dodatnich liczb ($N,K\le10^6$, $A_i\le10^9$). Można wykonać co najwyżej $K$ operacji $A_i\gets\lfloor A_i/2\rfloor$. Wyznaczyć minimalną sumę.

**Przykład:** `20 7 5 4`, $K=3\Rightarrow$ `17`.

## Pomysł i algorytm

Zysk z podzielenia $x$ wynosi $x-\lfloor x/2\rfloor=\lceil x/2\rceil$ i rośnie z $x$, więc zawsze dzielimy największy element (kopiec maksimum). Po podzieleniu wkładamy $\lfloor x/2\rfloor$ z powrotem. Gdy największy to 0, kończymy.

## Krok po kroku (przejście przez kod)

Co najwyżej K operacji A[i] -> floor(A[i]/2), minimalna suma.
Zachłannie: zawsze dzielimy największy element (kopiec).

### `rozwiazanie`

```python
def rozwiazanie(a, k):
    kopiec = [-x for x in a]  # kopiec maksimum przez ujemne wartości
    heapq.heapify(kopiec)
    for _ in range(k):
        x = -kopiec[0]
        if x == 0:
            break
        heapq.heapreplace(kopiec, -(x // 2))
    return -sum(kopiec)
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O((N+K)\log N)$.

## Przykład

Wejście:
```
4 3
20 7 5 4
```
Wyjście:
```
17
```

## Pliki

- [`zad2.py`](zad2.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad2.cpp`](zad2.cpp) — rozwiązanie w C++17
- [`zad2.ipynb`](zad2.ipynb) — notebook z objaśnieniem krok po kroku
