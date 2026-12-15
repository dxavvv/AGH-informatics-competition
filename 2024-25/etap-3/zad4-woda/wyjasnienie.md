# Zadanie 4: Woda
*Etap III, 2024/25*

## Treść

Pojemniki o pojemnościach $C_1>\dots>C_N$ ($3\le N\le6$, $C_i\le100$); pierwszy jest pełny, reszta pusta. Przelewamy wodę z jednego pojemnika do drugiego, aż źródło będzie puste lub cel pełny. Chcemy, by w pewnym pojemniku było dokładnie 1 litr, minimalizując łączną liczbę przelanych litrów, w co najwyżej 8 przelaniach. Brak: `BRAK`.

**Przykład:** `20 12 7 2` $\Rightarrow$ `15`.

## Pomysł i algorytm

Stan to wektor zawartości pojemników (suma stała $=C_1$). Wykonujemy 8 rund; w każdej dla każdego dotąd osiągniętego stanu próbujemy wszystkich przelań $i\to j$ ilością $\min(s_i,C_j-s_j)$ i zapamiętujemy najmniejszy koszt (litry) dojścia do stanu przy $\le m$ przelaniach. Na końcu minimum kosztów po stanach zawierających wartość 1.

## Krok po kroku (przejście przez kod)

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


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(8\cdot|\text{stany}|\cdot N^2)$; liczba stanów w praktyce rzędu $10^5$.

## Przykład

Wejście:
```
4
20 12 7 2
```
Wyjście:
```
15
```

## Pliki

- [`zad4.py`](zad4.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad4.cpp`](zad4.cpp) — rozwiązanie w C++17
- [`zad4.ipynb`](zad4.ipynb) — notebook z objaśnieniem krok po kroku
