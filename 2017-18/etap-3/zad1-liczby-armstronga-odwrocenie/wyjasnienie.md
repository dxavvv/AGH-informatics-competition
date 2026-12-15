# Zadanie 1: Liczby Armstronga – odwrócenie
*Etap III, 2017/18*

## Treść

Dla $N$-cyfrowej liczby suma $N$-tych potęg jej cyfr jest też liczbą $N$-cyfrową. Dla danego wyniku $n<10^{11}$ znaleźć największą liczbę, która go daje. Przykład: $216\to 600$ (354, 543 i 600 dają 216).

## Pomysł i algorytm

$N$ to liczba cyfr $n$. Suma nie zależy od kolejności cyfr, więc przeglądamy multizbiory $N$ cyfr (co najwyżej $\binom{N+9}{9}\approx 1,7\cdot 10^5$); z pasujących bierzemy cyfry ułożone malejąco (liczba bez zera wiodącego).

## Krok po kroku (przejście przez kod)

Dla liczby N-cyfrowej suma N-tych potęg jej cyfr daje n (też N-cyfrowe), więc
N = liczba cyfr n. Suma nie zależy od kolejności cyfr: przeglądamy multizbiory
N cyfr (C(N+9,9) <= ok. 170 tys. dla N=11), a z pasujących bierzemy cyfry
ułożone malejąco (największa liczba).

### `rozwiazanie`

```python
def rozwiazanie(n):
    k = len(str(n))
    pot = [d ** k for d in range(10)]
    wynik = -1
    for kombinacja in combinations_with_replacement(range(9, -1, -1), k):
        if sum(pot[d] for d in kombinacja) == n and kombinacja[0] != 0:
            wynik = max(wynik, int("".join(map(str, kombinacja))))
    return wynik
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O\!\left(\binom{N+9}{9}\cdot N\right)$.

## Przykład

Wejście:
```
216
```
Wyjście:
```
600
```

## Pliki

- [`zad1.py`](zad1.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad1.cpp`](zad1.cpp) — rozwiązanie w C++17
- [`zad1.ipynb`](zad1.ipynb) — notebook z objaśnieniem krok po kroku
