# Zadanie 4: Trip
*Etap I, 2026/27*

## 1. Treść

Dany jest nieskierowany graf ważony ($V\le100$ wierzchołków, wagi $\le200$,
wagi krawędzi parami różne) oraz wierzchołki $s$ i $d$. Należy znaleźć ścieżkę
z $s$ do $d$ o najmniejszej sumie wag, w której wagi kolejnych krawędzi
*ściśle maleją*. Jeśli ścieżki nie ma, wypisać `BRAK`.

(krawędzie 31, 29, 23, 17, 13).

## 2. Przykład

Wejście:
```
11 15 0 10
0 1 53
2 0 31
3 0 20
1 4 47
2 5 12
2 6 29
3 7 15
4 8 43
5 8 19
5 10 13
5 9 17
6 9 23
7 9 10
10 8 40
10 9 24
```
Wyjście:
```
113
```

## 3. Intuicja

Skoro wagi kolejnych krawędzi mają maleć, to przetwarzając krawędzie od najcięższej do najlżejszej, każda ścieżka zbudowana z już przetworzonych krawędzi automatycznie ma malejące wagi.

## 4. Algorytm

- Niech $dist[x]$ oznacza najmniejszą długość dopuszczalnej ścieżki z $s$
  do $x$ wykorzystującej dotąd tylko krawędzie cięższe od bieżącej;
  $dist[s]=0$, reszta $\infty$.
- Sortujemy krawędzie malejąco wg wagi i przetwarzamy je po kolei.
  Dla krawędzi $(u,v,w)$ (w obu kierunkach):
  $dist[v]\gets\min(dist[v],dist[u]+w)$ oraz symetrycznie dla $u$.
- Ponieważ krawędzie są przetwarzane od najcięższej, każda ścieżka
  zbudowana z dotychczasowych krawędzi ma wagi malejące.
- Krawędzie o jednakowej wadze (gdyby wystąpiły) przetwarzamy grupą
  na podstawie starych wartości $dist$, by nie połączyć ich w jedną ścieżkę.
- Wynik: $dist[d]$ lub `BRAK`, gdy $dist[d]=\infty$.
Powtórzenie wierzchołka nie poprawia wyniku (usunięcie cyklu zmniejsza sumę
i zachowuje malejące wagi), więc rozważanie „spacerów” jest poprawne.

## 5. Dlaczego to działa

Krawędź (u,v,w) może przedłużyć tylko ścieżki zbudowane z krawędzi cięższych (już przetworzonych), a wagi są parami różne – więc nie ma ryzyka użycia dwóch krawędzi o tej samej wadze. dist[x] to najlepsza długość takiej ścieżki.

## 6. Przykład krok po kroku

Krawędzie wagi 31, 29, 23, 17, 13 wzdłuż ścieżki s→…→d są przetwarzane w tej kolejności, więc dist rośnie o 31, potem 29 itd. – całkowita długość to 113.

## 7. Kod krok po kroku

Najkrótsza ścieżka z s do d, w której wagi krawędzi ściśle maleją.
Krawędzie przetwarzamy od najcięższej do najlżejszej (relaksacja typu DP).

### `rozwiazanie`

```python
def rozwiazanie(v, krawedzie, s, d):
    # dist[x] = najkrótsza długość ścieżki z s do x, której ostatnia
    # krawędź jest nie lżejsza niż aktualnie przetwarzana waga.
    dist = [NIESKONCZONOSC] * v
    dist[s] = 0
    krawedzie = sorted(krawedzie, key=lambda e: -e[2])
    i = 0
    while i < len(krawedzie):
        j = i
        while j < len(krawedzie) and krawedzie[j][2] == krawedzie[i][2]:
            j += 1  # grupa krawędzi o tej samej wadze (nie wolno ich łączyć)
        nowe = dist[:]
        for a, b, w in krawedzie[i:j]:
            nowe[b] = min(nowe[b], dist[a] + w)
            nowe[a] = min(nowe[a], dist[b] + w)
        dist = nowe
        i = j
    return dist[d]
```

1. dist[x] = najkrótsza długość ścieżki z s do x, której ostatnia
2. krawędź jest nie lżejsza niż aktualnie przetwarzana waga.

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(E\log E + E)$ | $O(V+E)$ |
| Podejście naiwne (przeszukiwanie wszystkich ścieżek z DFS i sprawdzanie malejących wag) | $O(V!)$ | – |

**Dlaczego tak:** Sortowanie krawędzi: O(E log E); potem każda krawędź jest relaksowana raz w każdą stronę: O(E). Pamięć: lista krawędzi i tablica dist.

Zmienna *n*: E – liczba krawędzi.

Dla n = 4950 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 6,1·10⁴ operacji, a podejście naiwne (przeszukiwanie wszystkich ścieżek z DFS i sprawdzanie malejących wag) – ≈ 6,1·10¹⁶¹⁴⁰.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Brak ścieżki ⇒ BRAK; krawędź przetwarzamy w obu kierunkach; s=d.

## Pliki

- [`zad4.py`](zad4.py) – Python
- [`zad4.cpp`](zad4.cpp) – C++17
- [`zad4.ipynb`](zad4.ipynb) – notebook
- [`zad4.pdf`](zad4.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
