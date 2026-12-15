# Zadanie 1: Number of islands
*Etap I, 2024/25*

## 1. Treść

Dana jest siatka $m\times n$ ($m,n\le500$) z polami morza (`s`) i lądu (`l`). Ruch to przejście na sąsiednie (4 kierunki) pole lądu lub wyjście poza obszar z pola brzegowego. Należy policzyć pola lądu, z których nie można wyjść poza obszar.

## 2. Przykład

Wejście:
```
4 4
slls
ssls
slss
ssss
```
Wyjście:
```
1
```

## 3. Intuicja

Zamiast pytać „z którego pola da się uciec”, odwracamy pytanie: zaczynamy od pól brzegowych (stąd można wyjść) i rozchodzimy się po lądzie.

## 4. Algorytm

Przeszukiwanie wszerz (BFS) rozpoczynamy ze wszystkich pól lądu leżących na brzegu – to pola, z których można wyjść. Oznaczamy wszystkie osiągalne pola lądu. Odpowiedzią jest liczba pól lądu nieoznaczonych.

## 5. Dlaczego to działa

Pole lądu jest „wolne”, wtedy i tylko wtedy gdy łączy je ścieżka po lądzie z polem brzegowym; BFS ze wszystkich brzegowych pól lądu oznacza dokładnie te pola.

## 6. Przykład krok po kroku

Dla siatki 4×4 ze środkową jeziorną wyspą lądu otoczoną morzem: pola wyspy nie są oznaczone przez BFS, więc to one są liczone.

## 7. Kod krok po kroku

Liczymy pola lądu, z których nie da się wyjść poza planszę.
BFS od lądów leżących na brzegu; pozostałe lądy są szukane.

### `rozwiazanie`

```python
def rozwiazanie(g):
    m, n = len(g), len(g[0])
    odw = [[False] * n for _ in range(m)]
    q = deque()
    for i in range(m):
        for j in range(n):
            if (i in (0, m - 1) or j in (0, n - 1)) and g[i][j] == "l":
                odw[i][j] = True
                q.append((i, j))
    while q:
        i, j = q.popleft()
        for a, b in ((i + 1, j), (i - 1, j), (i, j + 1), (i, j - 1)):
            if 0 <= a < m and 0 <= b < n and g[a][b] == "l" and not odw[a][b]:
                odw[a][b] = True
                q.append((a, b))
    return sum(g[i][j] == "l" and not odw[i][j] for i in range(m) for j in range(n))
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(m\cdot n)$ | $O(m\cdot n)$ |
| Podejście naiwne (osobne przeszukiwanie z każdego pola lądu) | $O((mn)^2)$ | – |

**Dlaczego tak:** Każde pole odwiedzamy najwyżej raz w BFS. Pamięć: tablica odwiedzonych + kolejka.

Zmienna *n*: liczba pól siatki m·n (n=500⇒250 000).

Dla n = 500 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 2,5·10⁵ operacji, a podejście naiwne (osobne przeszukiwanie z każdego pola lądu) – ≈ 6,2·10¹⁰.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Pola brzegowe są od razu wolne; wyspy w „jeziorze” liczą się jako uwięzione; brak lądu na brzegu.

## Pliki

- [`zad1.py`](zad1.py) – Python
- [`zad1.cpp`](zad1.cpp) – C++17
- [`zad1.ipynb`](zad1.ipynb) – notebook
- [`zad1.pdf`](zad1.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
