# Zadanie 3: Pary
*Etap I, 2020/21*

## 1. Treść

Element $A_i$ ma parę, jeśli istnieje element $A_j\ne A_i$ z przedziału $[A_i-K,A_i+K]$. Policzyć elementy mające parę ($N,K\le10^6$).

**Przykład:** `5 5 7 9 15 2 15`, $K=3\Rightarrow$ `5`.

## 2. Przykład

Wejście:
```
7 3
5 5 7 9 15 2 15
```
Wyjście:
```
5
```

## 3. Intuicja

Element ma parę, gdy w posortowanej liście unikalnych wartości jego sąsiad różni się o ≤K.

## 4. Algorytm

Sortujemy unikalne wartości z krotnościami. Wartość $x$ ma parę wtedy i tylko wtedy, gdy jej sąsiad w posortowanej liście unikalnych wartości (poprzedni lub następny) różni się od niej o co najwyżej $K$. Sumujemy krotności takich wartości.

## 5. Dlaczego to działa

Najbliższe różne wartości to bezpośredni poprzednik i następnik, więc wystarczy sprawdzić tylko ich.

## 6. Przykład krok po kroku

A=(1,2,10), K=1: 1 i 2 mają parę, 10 nie ⇒ wynik 2.

## 7. Kod krok po kroku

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

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N\log N)$ | $O(N)$ |
| Podejście naiwne (porównanie każdej pary elementów) | $O(N^2)$ | – |

**Dlaczego tak:** Sortowanie wartości: O(N log N); potem liniowy przegląd sąsiadów. Pamięć: tablica wartości i krotności.

Zmienna *n*: N – rozmiar tablicy.

Dla n = 10⁶ (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 2,0·10⁷ operacji, a podejście naiwne (porównanie każdej pary elementów) – ≈ 1,0·10¹².

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Powtórzenia (element z drugim egzemplarzem tej samej wartości nie ma pary przez to).

## Pliki

- [`zad3.py`](zad3.py) – Python
- [`zad3.cpp`](zad3.cpp) – C++17
- [`zad3.ipynb`](zad3.ipynb) – notebook
- [`zad3.pdf`](zad3.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
