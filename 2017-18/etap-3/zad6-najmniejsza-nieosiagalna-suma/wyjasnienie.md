# Zadanie 6: Najmniejsza nieosiągalna suma
*Etap III, 2017/18*

## 1. Treść

Dane $N\le 20$ liczb $S_i\le 10^5$. Znaleźć najmniejszą dodatnią liczbę całkowitą, której nie da się uzyskać jako sumy podzbioru. Przykład: $(5,1,2)\to 4$.

## 2. Przykład

Wejście:
```
3
5 1 2
```
Wyjście:
```
4
```

## 3. Intuicja

Jeśli osiągalne są 1..cur−1 i x≤cur, to osiągalne 1..cur+x−1.

## 4. Algorytm

Sortujemy rosnąco i trzymamy $cur$: wszystkie liczby $1..cur-1$ są osiągalne. Dla kolejnego $x\le cur$ osiągalne stają się $1..cur+x-1$ (czyli $cur\mathrel{+}=x$); gdy $x>cur$, wynikiem jest $cur$.

## 5. Dlaczego to działa

Indukcja po posortowanych elementach.

## 6. Przykład krok po kroku

(5,1,2): posortowane 1,2,5: cur=1→2→4; 5>4 ⇒ 4.

## 7. Kod krok po kroku

Najmniejsza dodatnia liczba, której nie da się uzyskać jako suma podzbioru.
Sortujemy; jeśli osiągalne są wszystkie 1..cur-1 i kolejny x <= cur,
to osiągalne są 1..cur+x-1. Wejście: N, potem N liczb.

### `rozwiazanie`

```python
def rozwiazanie(s):
    cur = 1
    for x in sorted(s):
        if x > cur:
            break
        cur += x
    return cur
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N\log N)$ | $O(N)$ |
| Podejście naiwne (sprawdzenie sum wszystkich podzbiorów) | $O(2^N)$ | – |

**Dlaczego tak:** Sortowanie + jeden przebieg. Pamięć O(N).

Zmienna *n*: N≤20.

Dla n = 20 (maksymalny rozmiar danych) rozwiązanie wykonuje 86 operacji, a podejście naiwne (sprawdzenie sum wszystkich podzbiorów) – ≈ 1,0·10⁶.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Pierwszy element >1 ⇒ wynik 1.

## 10. Uwagi

Wejście: N, potem liczby S_i.

## Pliki

- [`zad6.py`](zad6.py) – Python
- [`zad6.cpp`](zad6.cpp) – C++17
- [`zad6.ipynb`](zad6.ipynb) – notebook
- [`zad6.pdf`](zad6.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
