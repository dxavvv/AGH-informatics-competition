# Zadanie 1: Sudoku
*Etap III, 2022/23*

## 1. Treść

W poprawnym sudoku $9\times9$ zamieniono miejscami dwa małe kwadraty $3\times3$ (numerowane wierszami 1–9). Wskazać numery zamienionych kwadratów rosnąco.

## 2. Przykład

Wejście:
```
8 1 2 7 5 3 6 4 9
9 4 3 6 8 2 1 7 5
6 7 5 4 9 1 2 8 3
1 5 4 3 6 8 8 9 6
3 6 9 9 1 7 7 2 1
2 8 7 4 5 2 5 3 4
5 2 1 9 7 4 2 3 7
4 3 8 5 2 6 8 4 5
7 9 6 3 1 8 1 6 9
```
Wyjście:
```
5 9
```

## 3. Intuicja

Par zamienianych kwadratów jest tylko C(9,2)=36, więc wystarczy sprawdzić wszystkie.

## 4. Algorytm

Par kwadratów jest $\binom92=36$. Dla każdej zamieniamy kwadraty i sprawdzamy poprawność sudoku (w każdym wierszu, kolumnie i kwadracie cyfry 1–9, maski bitowe); pierwsza poprawna para jest odpowiedzią.

## 5. Dlaczego to działa

Po zamianie dwóch dobrych kwadratów sudoku jest poprawne wtedy i tylko wtedy, gdy zamieniono właściwą parę.

## 6. Przykład krok po kroku

Przykład z PDF: zamieniono kwadrat środkowy (5) i prawy dolny (9) ⇒ 5 9.

## 7. Kod krok po kroku

W poprawnym sudoku zamieniono dwa małe kwadraty 3x3 (numerowane wierszami
1..9). Próbujemy wszystkie 36 par; poprawne sudoku po zamianie wskazuje parę.

### `poprawne`

```python
def poprawne(t):
    cel = set(range(1, 10))
    for i in range(9):
        if set(t[i]) != cel or {t[r][i] for r in range(9)} != cel:
            return False
    for br in range(0, 9, 3):
        for bc in range(0, 9, 3):
            if {t[br + i][bc + j] for i in range(3) for j in range(3)} != cel:
                return False
    return True
```

### `zamien`

```python
def zamien(t, a, b):
    s = [w[:] for w in t]
    ra, ca = divmod(a, 3)
    rb, cb = divmod(b, 3)
    for i in range(3):
        for j in range(3):
            s[3 * ra + i][3 * ca + j], s[3 * rb + i][3 * cb + j] = \
                t[3 * rb + i][3 * cb + j], t[3 * ra + i][3 * ca + j]
    return s
```

### `rozwiazanie`

```python
def rozwiazanie(t):
    for a, b in combinations(range(9), 2):
        if poprawne(zamien(t, a, b)):
            return a + 1, b + 1
    return None
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(36\cdot 81)=O(1)$ | $O(81)$ |
| Podejście naiwne (ten sam algorytm (rozmiar stały)) | $O(1)$ | – |

**Dlaczego tak:** 36 par kwadratów, każda sprawdzana w 81 operacjach – stały koszt. Pamięć: tablica 9×9.

Zmienna *n*: stały rozmiar sudoku 9×9.

Dla n = 1 (maksymalny rozmiar danych) rozwiązanie wykonuje 1 operacji, a podejście naiwne (ten sam algorytm (rozmiar stały)) – 1.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Wyjście rosnąco.

## Pliki

- [`zad1.py`](zad1.py) – Python
- [`zad1.cpp`](zad1.cpp) – C++17
- [`zad1.ipynb`](zad1.ipynb) – notebook
- [`zad1.pdf`](zad1.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
