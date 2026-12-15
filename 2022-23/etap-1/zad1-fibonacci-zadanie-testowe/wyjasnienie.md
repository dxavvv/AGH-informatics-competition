# Zadanie 1: Fibonacci (zadanie testowe)
*Etap I, 2022/23*

## Treść

Sprawdzić, czy liczba naturalna $N\le10^{20}$ jest iloczynem dwóch różnych wyrazów ciągu Fibonacciego. Odpowiedź: `TAK` lub `NIE`. Przyjęto ciąg $1,1,2,3,5,\dots$ i różne *pozycje* (więc $1=1\cdot1$ daje `TAK`).

**Przykłady:** $39=3\cdot13\Rightarrow$ `TAK`; $38\Rightarrow$ `NIE`.

## Pomysł i algorytm

Wyrazów Fibonacciego nie większych od $10^{20}$ jest ok.\ 100. Dla każdej pary pozycji $i<j$ sprawdzamy, czy $F_iF_j=N$ (w C++ przez $N\bmod F_j=0$ i $N/F_j=F_i$, żeby uniknąć przepełnienia; liczby w `__int128`).

## Krok po kroku (przejście przez kod)

Czy N (<= 10^20) jest iloczynem dwóch różnych (co do pozycji) wyrazów
ciągu Fibonacciego 1, 1, 2, 3, 5, ...?

### `rozwiazanie`

```python
def rozwiazanie(n):
    f = [1, 1]
    while f[-1] <= n:
        f.append(f[-1] + f[-2])
    return any(f[i] * f[j] == n for i in range(len(f)) for j in range(i + 1, len(f)))
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(\log^2 N)$.

## Przykład

Wejście:
```
38
```
Wyjście:
```
NIE
```

## Uwagi

Liczą się różne *pozycje* w ciągu 1, 1, 2, 3, … (więc dla N = 1 odpowiedź to TAK).

## Pliki

- [`zad1.py`](zad1.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad1.cpp`](zad1.cpp) — rozwiązanie w C++17
- [`zad1.ipynb`](zad1.ipynb) — notebook z objaśnieniem krok po kroku
