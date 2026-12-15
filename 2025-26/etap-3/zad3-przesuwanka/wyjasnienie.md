# Zadanie 3: Przesuwanka
*Etap III, 2025/26*

## Treść

Układanka $4\times4$ (15 klocków i puste pole 0). W co najwyżej $k\le10$ ruchach ułożyć klocki tak, by suma czterech środkowych była liczbą pierwszą; spośród rozwiązań wybrać największą sumę. Brak rozwiązania: `0`.

## Pomysł i algorytm

Układów osiągalnych w $\le k$ ruchach jest co najwyżej $\sum_{i\le k}3^i$ (puste pole ma $\le4$ sąsiadów, bez cofania $\le3$). BFS po warstwach z zapamiętywaniem odwiedzonych układów; dla każdego układu liczymy sumę środkowych klocków i zapamiętujemy największą pierwszą (sumy należą do $[10,54]$).

## Krok po kroku (przejście przez kod)

Przeszukujemy wszystkie układy osiągalne w co najwyżej K ruchach (BFS po
warstwach, <= 3^10 stanów) i wybieramy największą pierwszą sumę czterech
środkowych klocków; brak -> 0.

### `rozwiazanie`

```python
def rozwiazanie(k, plansza):
    start = tuple(plansza)
    odwiedzone = {start}
    warstwa = [start]
    najlepsza = 0

    def ocen(st):
        s = sum(st[i] for i in SRODEK)
        return s if s in PIERWSZE else 0

    najlepsza = ocen(start)
    for _ in range(k):
        nowa = []
        for st in warstwa:
            z = st.index(0)
            r, c = divmod(z, 4)
            for dr, dc in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                nr, nc = r + dr, c + dc
                if 0 <= nr < 4 and 0 <= nc < 4:
                    p = nr * 4 + nc
                    l = list(st)
                    l[z], l[p] = l[p], 0
                    t = tuple(l)
                    if t not in odwiedzone:
                        odwiedzone.add(t)
                        nowa.append(t)
                        najlepsza = max(najlepsza, ocen(t))
        warstwa = nowa
    return najlepsza
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(3^k)$ stanów, $k\le10$.

## Przykład

Wejście:
```
5
7 10 8 6
4 5 9 2
0 11 13 15
12 14 1 3
```
Wyjście:
```
47
```

## Pliki

- [`zad3.py`](zad3.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad3.cpp`](zad3.cpp) — rozwiązanie w C++17
- [`zad3.ipynb`](zad3.ipynb) — notebook z objaśnieniem krok po kroku
