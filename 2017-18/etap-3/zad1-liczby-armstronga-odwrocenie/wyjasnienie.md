# Zadanie 1: Liczby Armstronga – odwrócenie
*Etap III, 2017/18*

## 1. Treść

Dla $N$-cyfrowej liczby suma $N$-tych potęg jej cyfr jest też liczbą $N$-cyfrową. Dla danego wyniku $n<10^{11}$ znaleźć największą liczbę, która go daje. Przykład: $216\to 600$ (354, 543 i 600 dają 216).

## 2. Przykład

Wejście:
```
216
```
Wyjście:
```
600
```

## 3. Intuicja

Suma N-tych potęg nie zależy od kolejności cyfr.

## 4. Algorytm

$N$ to liczba cyfr $n$. Suma nie zależy od kolejności cyfr, więc przeglądamy multizbiory $N$ cyfr (co najwyżej $\binom{N+9}{9}\approx 1,7\cdot 10^5$); z pasujących bierzemy cyfry ułożone malejąco (liczba bez zera wiodącego).

## 5. Dlaczego to działa

Z pasujących multizbiorów bierzemy cyfry malejąco – największa liczba.

## 6. Przykład krok po kroku

n=216 (N=3): 354,543,600 ⇒ 600.

## 7. Kod krok po kroku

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

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O\!\left(\binom{N+9}{9}\cdot N\right)$ | $O(N)$ |
| Podejście naiwne (przegląd wszystkich liczb N-cyfrowych) | $O(10^N)$ | – |

**Dlaczego tak:** Multizbiorów N cyfr jest C(N+9,9)≈1.7·10⁵ dla N=11. Pamięć O(N).

Zmienna *n*: N – liczba cyfr (≤11).

Dla n = 11 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 2,0·10³ operacji, a podejście naiwne (przegląd wszystkich liczb N-cyfrowych) – ≈ 1,4·10¹¹ (liczone dla n = 37 w wykładniku).

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Zero wiodące niedozwolone.

## Pliki

- [`zad1.py`](zad1.py) – Python
- [`zad1.cpp`](zad1.cpp) – C++17
- [`zad1.ipynb`](zad1.ipynb) – notebook
- [`zad1.pdf`](zad1.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
