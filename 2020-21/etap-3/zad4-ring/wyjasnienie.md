# Zadanie 4: Ring
*Etap III, 2020/21*

## Treść

Dany jest napis $s$ długości $n\ge 3$; nieskończenie okresowo $t=sss\dots$ Wybieramy przesunięcie $o\ge 0$ i liczbę pierwszą $p<n$ i budujemy napis $t[o],t[o+p],\dots,t[o+(n-1)p]$. Wypisać leksykograficznie najmniejszy możliwy. Przykład: `cba`$\to$`abc`.

## Pomysł i algorytm

Indeksy liczymy modulo $n$ (okres), więc istotne są $o\in[0,n)$ i $p$ pierwsze $<n$. Przeglądamy wszystkie pary i bierzemy minimum.

## Krok po kroku (przejście przez kod)

String t = s s s ...; wybieramy przesunięcie o i pierwszy krok p < n.
Wynik: t[o], t[o+p], ..., t[o+(n-1)p]; indeksy mod n (okres n). Przeglądamy
wszystkie (o, p) i bierzemy najmniejszy leksykograficznie napis.

### `pierwsza`

```python
def pierwsza(p):
    return p > 1 and all(p % d for d in range(2, int(p ** 0.5) + 1))
```


### `rozwiazanie`

```python
def rozwiazanie(s):
    n = len(s)
    kroki = [p for p in range(2, n) if pierwsza(p)]
    return min("".join(s[(o + i * p) % n] for i in range(n)) for o in range(n) for p in kroki)
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(n^2\cdot\pi(n))$, tj. ok. $O(n^3/\log n)$.

## Przykład

Wejście:
```
cba
```
Wyjście:
```
abc
```

## Pliki

- [`zad4.py`](zad4.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad4.cpp`](zad4.cpp) — rozwiązanie w C++17
- [`zad4.ipynb`](zad4.ipynb) — notebook z objaśnieniem krok po kroku
