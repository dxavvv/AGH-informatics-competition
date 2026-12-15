# Zadanie 1: Fibonacci (zadanie testowe)
*Etap I, 2022/23*

## 1. Treść

Sprawdzić, czy liczba naturalna $N\le10^{20}$ jest iloczynem dwóch różnych wyrazów ciągu Fibonacciego. Odpowiedź: `TAK` lub `NIE`. Przyjęto ciąg $1,1,2,3,5,\dots$ i różne *pozycje* (więc $1=1\cdot1$ daje `TAK`).

**Przykłady:** $39=3\cdot13\Rightarrow$ `TAK`; $38\Rightarrow$ `NIE`.

## 2. Przykład

Wejście:
```
38
```
Wyjście:
```
NIE
```

## 3. Intuicja

Wyrazów Fibonacciego do 10^20 jest tylko ~100. Sprawdzamy wszystkie pary pozycji.

## 4. Algorytm

Wyrazów Fibonacciego nie większych od $10^{20}$ jest ok.\ 100. Dla każdej pary pozycji $i<j$ sprawdzamy, czy $F_iF_j=N$ (w C++ przez $N\bmod F_j=0$ i $N/F_j=F_i$, żeby uniknąć przepełnienia; liczby w `__int128`).

## 5. Dlaczego to działa

Wystarczy sprawdzić iloczyny par pozycji i<j, bo iloczyn dwóch różnych pozycji to jedyna dozwolona postać.

## 6. Przykład krok po kroku

39=3·13 (F4·F7) ⇒ TAK; 38 ⇒ NIE.

## 7. Kod krok po kroku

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

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(F^2)=O(\log^2 N)$ | $O(\log N)$ |
| Podejście naiwne (przeglądanie wszystkich dzielników N) | $O(\sqrt N)$ | – |

**Dlaczego tak:** Wyrazów Fibonacciego ≤ N jest O(log N), więc par O(log² N). Pamięć: lista wyrazów O(log N).

Zmienna *n*: N – liczba (do 10^20; F≈100 wyrazów Fibonacciego).

Dla n = 10²⁰ (maksymalny rozmiar danych) rozwiązanie wykonuje 66 operacji, a podejście naiwne (przeglądanie wszystkich dzielników N) – ≈ 1,0·10¹⁰.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

N=1 ⇒ TAK (1·1 z różnych pozycji); duże liczby 128-bitowe w C++.

## 10. Uwagi

Liczą się różne *pozycje* w ciągu 1, 1, 2, 3, … (więc dla N = 1 odpowiedź to TAK).

## Pliki

- [`zad1.py`](zad1.py) – Python
- [`zad1.cpp`](zad1.cpp) – C++17
- [`zad1.ipynb`](zad1.ipynb) – notebook
- [`zad1.pdf`](zad1.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
