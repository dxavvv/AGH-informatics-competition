# Zadanie 3: Przedziały
*Etap III, 2022/23*

## 1. Treść

Przedziały domknięte $[a_i,b_i]$ generuje funkcja `gen(X,Y)` (generator liniowy modulo $2^{32}$, $X,Y\in[5,10^6]$). Znaleźć przedział zawierający najwięcej innych przedziałów i wypisać ich liczbę.

**Przykład:** `5 10` $\Rightarrow$ `3`.

## 2. Przykład

Wejście:
```
5 10
```
Wyjście:
```
3
```

## 3. Intuicja

Przedział j jest zawarty w i, gdy a_j≥a_i i b_j≤b_i – dominacja dwuwymiarowa.

## 4. Algorytm

Przedział $j$ jest zawarty w $i$ wtedy i tylko wtedy, gdy $a_j\ge a_i$ i $b_j\le b_i$. Sortujemy przedziały malejąco po $a$ i przetwarzamy grupami o równym $a$; do drzewa Fenwicka (indeksowanego wartością $b$) dodajemy całą grupę, a potem dla każdego jej przedziału zliczamy dodane z $b_j\le b_i$ (minus 1 – on sam). Identyczne przedziały liczą się jako zawarte.

## 5. Dlaczego to działa

Sortując malejąco po a i grupując po a, każde zapytanie o b_j≤b_i zlicza dokładnie przedziały zawarte w i.

## 6. Przykład krok po kroku

Przykład: gen(5,10) ⇒ [3,6],[3,6],[5,6],[3,4],[1,4]; pierwszy zawiera [3,6],[5,6],[3,4] – odliczamy siebie ⇒ 3.

## 7. Kod krok po kroku

Przedziały generuje funkcja gen(X, Y) (generator liniowy mod 2^32).
Szukamy przedziału zawierającego najwięcej innych przedziałów
([a_j,b_j] w [a_i,b_i], j != i; identyczne przedziały liczą się).
Przetwarzamy przedziały malejąco po a (grupami równych a) i drzewem
Fenwicka po b liczymy, ile wcześniej dodanych ma b_j <= b_i.

### `generuj`

```python
def generuj(x, y):
    p = 6
    przedzialy = []
    for _ in range(x):
        while True:
            p = (p * 134775813 + 1) % 4294967296
            a = p % y
            p = (p * 134775813 + 1) % 4294967296
            b = p % y
            if b >= a:
                break
        przedzialy.append((a, b))
    return przedzialy
```

### `rozwiazanie`

```python
def rozwiazanie(przedzialy, y):
    n = len(przedzialy)
    fen = [0] * (y + 2)

    def dodaj(i):
        i += 1
        while i <= y + 1:
            fen[i] += 1
            i += i & -i

    def suma(i):  # liczba dodanych z b <= i
        i += 1
        s = 0
        while i > 0:
            s += fen[i]
            i -= i & -i
        return s

    kolejnosc = sorted(range(n), key=lambda i: -przedzialy[i][0])
    najlepszy = 0
    i = 0
    while i < n:
        j = i
        a = przedzialy[kolejnosc[i]][0]
        while j < n and przedzialy[kolejnosc[j]][0] == a:
            dodaj(przedzialy[kolejnosc[j]][1])
            j += 1
        for t in range(i, j):
            najlepszy = max(najlepszy, suma(przedzialy[kolejnosc[t]][1]) - 1)  # bez siebie
        i = j
    return najlepszy
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(X\log Y)$ | $O(Y)$ |
| Podejście naiwne (porównanie każdej pary przedziałów) | $O(X^2)$ | – |

**Dlaczego tak:** Sortowanie O(X log X), drzewo Fenwicka O(log Y) na zapytanie. Pamięć: tablica Fenwicka O(Y).

Zmienna *n*: X – liczba przedziałów.

Dla n = 10⁶ (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 2,0·10⁷ operacji, a podejście naiwne (porównanie każdej pary przedziałów) – ≈ 1,0·10¹².

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Identyczne przedziały wzajemnie się zawierają.

## Pliki

- [`zad3.py`](zad3.py) – Python
- [`zad3.cpp`](zad3.cpp) – C++17
- [`zad3.ipynb`](zad3.ipynb) – notebook
- [`zad3.pdf`](zad3.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
