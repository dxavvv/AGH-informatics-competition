# Zadanie 5: Wyspy
*Etap I, 2023/24*

## 1. Treść

Wyspy $0..N-1$ ($7\le N\le50$) połączone są lotami (koszt 8), promami (5) i mostami (1); macierz kosztów jest symetryczna, 0 oznacza brak połączenia. Znaleźć najtańszą trasę z $A$ do $B$, w której na każdej wyspie pośredniej zmienia się środek transportu, lub $-1$.

**Przykład:** z wyspy 5 do 2 $\Rightarrow$ `13` (prom 5, samolot 8).

## 2. Przykład

Wejście:
```
7
5
2
0 5 1 8 0 0 0
5 0 0 1 0 8 0
1 0 0 8 0 0 8
8 1 8 0 5 0 1
0 0 0 5 0 1 0
0 8 0 0 1 0 5
0 0 8 1 0 5 0
```
Wyjście:
```
13
```

## 3. Intuicja

Warunek „zmień środek transportu na każdej wyspie pośredniej” zależy od ostatniego użytego typu – dołączamy go do stanu.

## 4. Algorytm

Algorytm Dijkstry na grafie stanów $(v,\text{ostatni typ})$. Typ połączenia jednoznacznie wynika z kosztu (8/5/1). Z $(v,t)$ idziemy krawędzią o koszcie $c\ne t$ do $(u,c)$. Na starcie $t=0$ (dowolny typ). Wynik: pierwszy wyjęty stan z wyspą $B$.

## 5. Dlaczego to działa

Dijkstra jest poprawna dla nieujemnych kosztów; stan zawiera całą informację potrzebną do sprawdzenia ograniczenia.

## 6. Przykład krok po kroku

Trasa lot–prom–most z kosztami 8+5+1=14, jeśli każde kolejne połączenie ma inny typ.

## 7. Kod krok po kroku

Najtańsza trasa A -> B, w której na każdej wyspie pośredniej zmieniamy
środek transportu (koszt 8 = samolot, 5 = prom, 1 = most).
Dijkstra po stanach (wyspa, ostatni środek transportu).

### `rozwiazanie`

```python
def rozwiazanie(n, a, b, mac):
    INF = float("inf")
    dist = {}
    kopiec = [(0, a, 0)]  # (koszt, wyspa, ostatni koszt/środek; 0 = start)
    while kopiec:
        d, v, ost = heapq.heappop(kopiec)
        if (v, ost) in dist:
            continue
        dist[(v, ost)] = d
        if v == b:
            return d
        for u in range(n):
            c = mac[v][u]
            if c and c != ost:  # zmiana środka transportu
                heapq.heappush(kopiec, (d + c, u, c))
    return -1
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N^2\log N)$ | $O(N)$ |
| Podejście naiwne (wszystkie ścieżki z zakazem powtórzenia środka transportu pod rząd) | $O(N!)$ | – |

**Dlaczego tak:** Dijkstra na grafie stanów (wyspa, ostatni typ): 4N stanów, O(N) krawędzi z każdego, kolejka priorytetowa daje log. Pamięć: tablica dist 4N.

Zmienna *n*: N – liczba wysp.

Dla n = 50 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,4·10⁴ operacji, a podejście naiwne (wszystkie ścieżki z zakazem powtórzenia środka transportu pod rząd) – ≈ 3,0·10⁶⁴.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Brak trasy ⇒ −1; start: dowolny typ; koszt jednoznacznie określa typ (8,5,1).

## Pliki

- [`zad5.py`](zad5.py) – Python
- [`zad5.cpp`](zad5.cpp) – C++17
- [`zad5.ipynb`](zad5.ipynb) – notebook
- [`zad5.pdf`](zad5.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
