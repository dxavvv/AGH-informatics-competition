# Zadanie 4: Skoczek
*Etap I, 2025/26*

## Treść

Tablica ma $N$ pól ($10\le N\le100$) z napojami energetycznymi $C_i\in[0,9]$. Skoczek zaczyna na pierwszym polu z energią 0, skacze w prawo; skok $i\to j$ kosztuje $j-i$ energii (nie może spaść poniżej 0). Po wylądowaniu (także na starcie) dodaje się napój z danego pola. Należy znaleźć minimalną liczbę skoków do ostatniego pola lub `BRAK`.

**Przykład:** `2 0 3 0 3 0 3 0 0 1` $\Rightarrow$ `4`.

## Pomysł i algorytm

- Stan to para (pole $i$, energia $e$); energia nie przekracza $9N$.
- BFS od stanu $(0,C_0)$. Z $(i,e)$ przechodzimy do $(j,\,e-(j-i)+C_j)$ dla $i<j\le i+e$.
- Pierwsze osiągnięcie dowolnego stanu $(N-1,\cdot)$ daje minimum. Brak $\Rightarrow$ `BRAK`.

## Krok po kroku (przejście przez kod)

BFS po stanach (pole, energia). Skok z i do j>i kosztuje j-i energii;
po wylądowaniu dodajemy napój z pola j.

### `rozwiazanie`

```python
def rozwiazanie(c):
    n = len(c)
    odl = {(0, c[0]): 0}
    kolejka = deque([(0, c[0])])
    while kolejka:
        i, e = kolejka.popleft()
        d = odl[(i, e)]
        if i == n - 1:
            return d
        for j in range(i + 1, min(n - 1, i + e) + 1):
            stan = (j, e - (j - i) + c[j])
            if stan not in odl:
                odl[stan] = d + 1
                kolejka.append(stan)
    return None
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Stanów $O(N\cdot 9N)$, każdy ma $O(N)$ przejść: $O(9N^3)$.

## Przykład

Wejście:
```
10
2 0 3 0 3 0 3 0 0 1
```
Wyjście:
```
4
```

## Pliki

- [`zad4.py`](zad4.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad4.cpp`](zad4.cpp) — rozwiązanie w C++17
- [`zad4.ipynb`](zad4.ipynb) — notebook z objaśnieniem krok po kroku
