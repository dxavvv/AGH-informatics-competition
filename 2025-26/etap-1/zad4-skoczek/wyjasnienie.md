# Zadanie 4: Skoczek
*Etap I, 2025/26*

## 1. Treść

Tablica ma $N$ pól ($10\le N\le100$) z napojami energetycznymi $C_i\in[0,9]$. Skoczek zaczyna na pierwszym polu z energią 0, skacze w prawo; skok $i\to j$ kosztuje $j-i$ energii (nie może spaść poniżej 0). Po wylądowaniu (także na starcie) dodaje się napój z danego pola. Należy znaleźć minimalną liczbę skoków do ostatniego pola lub `BRAK`.

**Przykład:** `2 0 3 0 3 0 3 0 0 1` $\Rightarrow$ `4`.

## 2. Przykład

Wejście:
```
10
2 0 3 0 3 0 3 0 0 1
```
Wyjście:
```
4
```

## 3. Intuicja

Stan skoczka to para (pole, energia). BFS po tym grafie stanów daje minimalną liczbę skoków, bo każdy skok kosztuje „1”.

## 4. Algorytm

- Stan to para (pole $i$, energia $e$); energia nie przekracza $9N$.
- BFS od stanu $(0,C_0)$. Z $(i,e)$ przechodzimy do $(j,\,e-(j-i)+C_j)$ dla $i<j\le i+e$.
- Pierwsze osiągnięcie dowolnego stanu $(N-1,\cdot)$ daje minimum. Brak $\Rightarrow$ `BRAK`.

## 5. Dlaczego to działa

BFS odwiedza stany w kolejności rosnącej liczby skoków, więc pierwsze osiągnięcie ostatniego pola (z dowolną energią) jest minimum.

## 6. Przykład krok po kroku

Dla 2 0 3 0 3 0 3 0 0 1: skoki długości 2,2,2,3 prowadzą do końca w 4 skokach (energia zbierana na polach 0,2,4,6).

## 7. Kod krok po kroku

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

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N^2\cdot 9N)$ | $O(9N^2)$ |
| Podejście naiwne (DFS po wszystkich ciągach skoków) | $O(2^N)$ | – |

**Dlaczego tak:** Stanów (pole, energia) jest N·9N, z każdego do N skoków. W praktyce znacznie mniej, bo energia jest ograniczona. Pamięć: tablica odwiedzonych stanów.

Zmienna *n*: N – liczba pól.

Dla n = 100 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁶ operacji, a podejście naiwne (DFS po wszystkich ciągach skoków) – ≈ 1,3·10³⁰.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Energia nie może spaść poniżej 0; napoje także na pierwszym polu; brak drogi ⇒ BRAK.

## Pliki

- [`zad4.py`](zad4.py) – Python
- [`zad4.cpp`](zad4.cpp) – C++17
- [`zad4.ipynb`](zad4.ipynb) – notebook
- [`zad4.pdf`](zad4.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
