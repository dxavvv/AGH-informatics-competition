# Zadanie 3: Przesuwanka
*Etap III, 2025/26*

## 1. Treść

Układanka $4\times4$ (15 klocków i puste pole 0). W co najwyżej $k\le10$ ruchach ułożyć klocki tak, by suma czterech środkowych była liczbą pierwszą; spośród rozwiązań wybrać największą sumę. Brak rozwiązania: `0`.

## 2. Przykład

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

## 3. Intuicja

Puste pole ma ≤4 sąsiadów, bez cofania ≤3 ruchy; dla k≤10 to ≈ 10^5 układów.

## 4. Algorytm

Układów osiągalnych w $\le k$ ruchach jest co najwyżej $\sum_{i\le k}3^i$ (puste pole ma $\le4$ sąsiadów, bez cofania $\le3$). BFS po warstwach z zapamiętywaniem odwiedzonych układów; dla każdego układu liczymy sumę środkowych klocków i zapamiętujemy największą pierwszą (sumy należą do $[10,54]$).

## 5. Dlaczego to działa

BFS po warstwach przegląda wszystkie układy w ≤k ruchach; dla każdego liczymy sumę środkowych klocków i zapamiętujemy największą pierwszą.

## 6. Przykład krok po kroku

Z przykładu z PDF: k=5 ⇒ wynik 47 (ruchy 4↓,5←,11↑,14↑).

## 7. Kod krok po kroku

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

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(3^k)$ | $O(3^k)$ |
| Podejście naiwne (BFS bez zapamiętywania odwiedzonych układów (z cofaniem)) | $O(4^k)$ | – |

**Dlaczego tak:** Układów osiągalnych w ≤k ruchach jest ≤Σ3^i. BFS z zapamiętaniem. Pamięć: zbiór odwiedzonych układów.

Zmienna *n*: k – liczba ruchów (≤10).

Dla n = 10 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10³ operacji, a podejście naiwne (BFS bez zapamiętywania odwiedzonych układów (z cofaniem)) – ≈ 1,0·10⁶ (liczone dla n = 20 w wykładniku).

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Brak rozwiązania ⇒ 0; sumy ∈ [10,54].

## Pliki

- [`zad3.py`](zad3.py) – Python
- [`zad3.cpp`](zad3.cpp) – C++17
- [`zad3.ipynb`](zad3.ipynb) – notebook
- [`zad3.pdf`](zad3.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
