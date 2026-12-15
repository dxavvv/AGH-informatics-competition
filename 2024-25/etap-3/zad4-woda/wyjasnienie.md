# Zadanie 4: Woda
*Etap III, 2024/25*

## 1. Treść

Pojemniki o pojemnościach $C_1>\dots>C_N$ ($3\le N\le6$, $C_i\le100$); pierwszy jest pełny, reszta pusta. Przelewamy wodę z jednego pojemnika do drugiego, aż źródło będzie puste lub cel pełny. Chcemy, by w pewnym pojemniku było dokładnie 1 litr, minimalizując łączną liczbę przelanych litrów, w co najwyżej 8 przelaniach. Brak: `BRAK`.

**Przykład:** `20 12 7 2` $\Rightarrow$ `15`.

## 2. Przykład

Wejście:
```
4
20 12 7 2
```
Wyjście:
```
15
```

## 3. Intuicja

Stan to wektor zawartości pojemników (suma stała); koszt to łącznie przelane litry.

## 4. Algorytm

Stan to wektor zawartości pojemników (suma stała $=C_1$). Wykonujemy 8 rund; w każdej dla każdego dotąd osiągniętego stanu próbujemy wszystkich przelań $i\to j$ ilością $\min(s_i,C_j-s_j)$ i zapamiętujemy najmniejszy koszt (litry) dojścia do stanu przy $\le m$ przelaniach. Na końcu minimum kosztów po stanach zawierających wartość 1.

## 5. Dlaczego to działa

Dla każdego stanu trzymamy minimalny koszt przy ≤m przelaniach; na końcu minimum po stanach z wartością 1.

## 6. Przykład krok po kroku

Pojemniki 20,12,7,2: minimalnie 15 litrów w 8 przelaniach (stany z PDF).

## 7. Kod krok po kroku

Pojemniki C1 > C2 > ... ; pierwszy pełny. Przelewanie z i do j: ilość
min(zawartość i, wolne miejsce w j). Chcemy dokładnie 1 litr w jakimś
pojemniku, minimalizując sumę przelanych litrów, w co najwyżej 8 przelaniach.
Po kolejnych "warstwach" (liczba przelań) utrzymujemy najmniejszy koszt
dojścia do każdego stanu.

### `rozwiazanie`

```python
def rozwiazanie(c):
    n = len(c)
    start = tuple([c[0]] + [0] * (n - 1))
    najlepsze = {start: 0}  # stan -> min koszt przy <= m przelaniach
    for _ in range(MAKS_PRZELAN):
        nowe = dict(najlepsze)
        for st, koszt in najlepsze.items():
            for i in range(n):
                if st[i] == 0:
                    continue
                for j in range(n):
                    if i == j:
                        continue
                    ile = min(st[i], c[j] - st[j])
                    if ile <= 0:
                        continue
                    l = list(st)
                    l[i] -= ile
                    l[j] += ile
                    t = tuple(l)
                    nk = koszt + ile
                    if nk < nowe.get(t, 1 << 60):
                        nowe[t] = nk
        najlepsze = nowe
    koszty = [k for st, k in najlepsze.items() if 1 in st]
    return min(koszty) if koszty else None
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(8\cdot|\text{stany}|\cdot N^2)$ | $O(|\text{stany}|\cdot N)$ |
| Podejście naiwne (DFS po wszystkich ciągach 8 przelań bez zapamiętywania stanów) | $O((N^2)^8)$ | – |

**Dlaczego tak:** 8 rund, w każdej każdy osiągnięty stan próbuje N² przelań. Pamięć: słownik stanów z kosztem.

Zmienna *n*: liczba stanów (≈10⁵).

Dla n = 16 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 6,6·10⁴ operacji, a podejście naiwne (DFS po wszystkich ciągach 8 przelań bez zapamiętywania stanów) – ≈ 7,9·10²⁸ (liczone dla n = 96 w wykładniku).

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

BRAK, gdy 1 litra nie da się uzyskać w ≤8 przelaniach.

## Pliki

- [`zad4.py`](zad4.py) – Python
- [`zad4.cpp`](zad4.cpp) – C++17
- [`zad4.ipynb`](zad4.ipynb) – notebook
- [`zad4.pdf`](zad4.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
