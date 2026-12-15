# Zadanie 1: Odcinki
*Etap I, 2019/20*

## Treść

Z odcinków o długości $AL$ budujemy $N$ odcinków o długości $DL$ (operacje: przecięcie, sklejenie), używając najmniej oryginałów, a przy tym najmniej cięć. Wypisać minimalną liczbę cięć.

**Przykłady:** `4 5 4` $\Rightarrow$ `3`; `5 500 1000` $\Rightarrow$ `3`.

## Pomysł i algorytm

Minimalna liczba oryginałów to $\lceil N\cdot DL/AL\rceil$. Układamy oryginały jeden za drugim (sklejanie jest bezkosztowe); granice docelowych odcinków wypadają w punktach $j\cdot DL$, $j=1..N$. Cięcie jest konieczne dokładnie w tych punktach, które nie są granicą oryginału, tj.\ gdy $(j\cdot DL)\bmod AL\ne0$ (dla $j=N$ jest to odcięcie reszty ostatniego oryginału).

## Krok po kroku (przejście przez kod)

Potrzebujemy N odcinków DL z jak najmniejszej liczby odcinków AL, a przy
tym z minimalną liczbą cięć. Układamy oryginały jeden za drugim (sklejanie
jest darmowe); granice docelowych odcinków wypadają w punktach j*DL.
Cięcie jest potrzebne w każdym punkcie j*DL (j=1..N), który nie jest
granicą oryginału, czyli gdy (j*DL) mod AL != 0.

### `rozwiazanie`

```python
def rozwiazanie(n, dl, al):
    return sum(1 for j in range(1, n + 1) if (j * dl) % al != 0)
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(N)$.

## Przykład

Wejście:
```
5 500 1000
```
Wyjście:
```
3
```

## Pliki

- [`zad1.py`](zad1.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad1.cpp`](zad1.cpp) — rozwiązanie w C++17
- [`zad1.ipynb`](zad1.ipynb) — notebook z objaśnieniem krok po kroku
