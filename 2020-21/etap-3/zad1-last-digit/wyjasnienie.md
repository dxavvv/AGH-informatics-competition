# Zadanie 1: Last Digit
*Etap III, 2020/21*

## 1. Treść

Dla danej liczby $S\le 10^{18}$ znaleźć liczbę $X$ taką, że $X+\lfloor X/10\rfloor+\lfloor X/100\rfloor+\dots=S$. Jeśli takiej liczby nie ma, wypisać $-1$. Przykład: $1370\to 1234$.

## 2. Przykład

Wejście:
```
1370
```
Wyjście:
```
1234
```

## 3. Intuicja

g(X)=X+⌊X/10⌋+⌊X/100⌋+… jest ściśle rosnąca, więc rozwiązanie jest jedyne.

## 4. Algorytm

Funkcja $g(X)=\sum_k \lfloor X/10^k\rfloor$ jest ściśle rosnąca, więc rozwiązanie jest jedyne i znajdujemy je wyszukiwaniem binarnym w $[1,S]$; na końcu sprawdzamy $g(X)=S$.

## 5. Dlaczego to działa

Rosnąca funkcja ⇒ binarne wyszukiwanie najmniejszego X z g(X)≥S; potem sprawdzamy równość.

## 6. Przykład krok po kroku

S=1370 ⇒ X=1234 (1234+123+12+1=1370).

## 7. Kod krok po kroku

Szukamy X takiego, że X + X//10 + X//100 + ... = S. Funkcja g(X) jest ściśle
rosnąca, więc stosujemy wyszukiwanie binarne w [1, S]; brak -> -1.

### `g`

```python
def g(x):
    s = 0
    while x:
        s += x
        x //= 10
    return s
```

### `rozwiazanie`

```python
def rozwiazanie(s):
    lo, hi = 1, s
    while lo < hi:
        mid = (lo + hi) // 2
        if g(mid) >= s:
            hi = mid
        else:
            lo = mid + 1
    return lo if g(lo) == s else -1
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(\log^2 S)$ | $O(1)$ |
| Podejście naiwne (przeglądanie wszystkich X od 1 do S) | $O(S\log S)$ | – |

**Dlaczego tak:** Wyszukiwanie binarne: log S kroków, każdy liczy g(X) w log X. Pamięć stała.

Zmienna *n*: S ≤ 10^18.

Dla n = 10¹⁸ (maksymalny rozmiar danych) rozwiązanie wykonuje 60 operacji, a podejście naiwne (przeglądanie wszystkich X od 1 do S) – ≈ 1,0·10¹⁸.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Brak rozwiązania ⇒ −1.

## Pliki

- [`zad1.py`](zad1.py) – Python
- [`zad1.cpp`](zad1.cpp) – C++17
- [`zad1.ipynb`](zad1.ipynb) – notebook
- [`zad1.pdf`](zad1.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
