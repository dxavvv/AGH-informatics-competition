# Zadanie 4: Działki
*Etap I, 2023/24*

## 1. Treść

Działki $1..N$ ($3\le N\le100$) mają ceny $C_i$. Sprzedane nie mogą być sąsiednie działki. Wyznaczyć maksymalny zysk.

**Przykład:** `12 8 4 13 5 9 2 8` $\Rightarrow$ `42`.

## 2. Przykład

Wejście:
```
8
12
8
4
13
5
9
2
8
```
Wyjście:
```
42
```

## 3. Intuicja

Klasyczny problem „rabusia” (house robber): dla każdej działki bierzemy ją (wtedy poprzednia pominięta) lub pomijamy.

## 4. Algorytm

DP po działkach: `bierz` – najlepszy zysk, gdy ostatnia działka jest sprzedana, `pomin` – gdy nie. Przejście: $\text{bierz}=text{pomin}+C_i$,

## 5. Dlaczego to działa

bierz_i = pomiń_{i−1}+C_i, pomiń_i = max(bierz_{i−1}, pomiń_{i−1}) – obejmuje wszystkie niesąsiednie wybory.

## 6. Przykład krok po kroku

Ceny 4,1,1,9: wybór 4+9=13 jest optymalny.

## 7. Kod krok po kroku

Maksymalna suma cen działek bez sąsiadujących (klasyczne DP).

### `rozwiazanie`

```python
def rozwiazanie(c):
    bierz, pomin = 0, 0  # najlepszy zysk z / bez ostatniej działki
    for x in c:
        bierz, pomin = pomin + x, max(bierz, pomin)
    return max(bierz, pomin)
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N)$ | $O(1)$ |
| Podejście naiwne (wszystkie podzbiory niesąsiednich działek) | $O(F_N)=O(\varphi^N)$ | – |

**Dlaczego tak:** Jedno przejście, dwie zmienne (bierz, pomiń). Pamięć stała.

Zmienna *n*: N – liczba działek.

Dla n = 100 (maksymalny rozmiar danych) rozwiązanie wykonuje 100 operacji, a podejście naiwne (wszystkie podzbiory niesąsiednich działek) – ≈ 1,3·10³⁰.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

N≥3; wszystkie ceny dodatnie, więc „pomiń” zawsze ≤ „bierz” w ostatniej parze.

## Pliki

- [`zad4.py`](zad4.py) – Python
- [`zad4.cpp`](zad4.cpp) – C++17
- [`zad4.ipynb`](zad4.ipynb) – notebook
- [`zad4.pdf`](zad4.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
