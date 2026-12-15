# Zadanie 2: Ogród z lustrami
*Etap III, 2023/24*

## 1. Treść

Ogród $N\times N$ ($N\le100$) z obustronnymi lustrami `/` i `\textbackslash` w środkach niektórych działek. Wejście od północy w lewym górnym rogu powinno widzieć wyjście od południa w prawym dolnym rogu. Ktoś przestawił jedno lustro (być może zmieniając kąt). Wskazać działkę, z której zabrać lustro, i działkę, na którą je położyć.

## 2. Przykład

Wejście:
```
5
..../
./...
.....
\../.
.\..\
```
Wyjście:
```
0 4
1 3
```

## 3. Intuicja

Symulujemy promień; stan to (komórka, kierunek). Zabieramy lustro, patrzymy, gdzie je postawić, by naprawić tor.

## 4. Algorytm

Promień śledzimy symulacją; stan to (komórka, kierunek). Dla każdego lustra $m$ (kandydata do zabrania) bez $m$: promień od wejścia do przodu (tor $F$) i od wyjścia wstecz (zbiór stanów, z których dochodzi się do wyjścia, jako stany „do przodu po odwróceniu kierunków). Lustro stawiamy w pustej komórce toru $F$ w jednej z dwóch orientacji, jeśli promień po odbiciu trafia w stan z tego zbioru (przycinanie); kandydata potwierdzamy pełną symulacją. Gdyby przycięty przebieg nic nie znalazł, wykonujemy przebieg bez przycinania. Z wielu możliwych par wybieramy leksykograficznie najmniejszą.

## 5. Dlaczego to działa

Kandydat jest zatwierdzany pełną symulacją, więc wynik jest poprawny; przycinanie ogranicza liczbę kandydatów.

## 6. Przykład krok po kroku

W przykładzie z PDF: zabieramy lustro z (0,4), kładziemy w (1,3).

## 7. Kod krok po kroku

Ktoś przestawił jedno lustro (być może zmieniając jego kąt) i zerwał
widoczność między wejściami. Dla każdego lustra (kandydata do zabrania)
śledzimy promień od wejścia do przodu oraz od wyjścia wstecz; lustro
stawiamy w komórce odwiedzonej przez promień z przodu tak, by promień
skręcił w stan, z którego dochodzi się do wyjścia. Każdego kandydata
weryfikujemy pełną symulacją. Wyjście: komórka (wiersz kolumna) skąd
zabrać i dokąd położyć lustro.

### `sledz` – Lista stanów (r,c,d) = promień wchodzi w komórkę (r,c) kierunkiem d;

```python
def sledz(n, lustra, r, c, d):
    """Lista stanów (r,c,d) = promień wchodzi w komórkę (r,c) kierunkiem d;
    zwraca też pozycję i kierunek po opuszczeniu planszy."""
    stany = []
    while 0 <= r < n and 0 <= c < n:
        stany.append((r, c, d))
        m = lustra.get((r, c))
        if m:
            d = ODBICIE[m][d]
        dr, dc = RUCH[d]
        r, c = r + dr, c + dc
    return stany, (r, c, d)
```

### `dziala`

```python
def dziala(n, lustra):
    _, (r, c, d) = sledz(n, lustra, 0, 0, 2)
    return (r, c, d) == (n, n - 1, 2)  # wychodzi dołem z (n-1, n-1)
```

### `rozwiazanie`

```python
def rozwiazanie(n, lustra):
    wszystkie = [(r, c) for r in range(n) for c in range(n)]
    rozwiazania = []
    for pruning in (True, False):
        for m in sorted(lustra):
            g = {k: v for k, v in lustra.items() if k != m}
            przod, _ = sledz(n, g, 0, 0, 2)
            dobre = set()
            if pruning:
                # stany "w przód", z których promień dochodzi do wyjścia
                wstecz, _ = sledz(n, g, n - 1, n - 1, 0)
                for r, c, din in wstecz:
                    dout = ODBICIE[g[(r, c)]][din] if (r, c) in g else din
                    dobre.add((r, c, (dout + 2) % 4))
            for r, c, d in przod:
                if (r, c) in g or (r, c) == m:
                    continue
                for o in "/\\":
                    if pruning:
                        nd = ODBICIE[o][d]
                        nr, nc = r + RUCH[nd][0], c + RUCH[nd][1]
                        if (nr, nc, nd) not in dobre and (nr, nc, nd) != (n, n - 1, 2):
                            continue
                    g2 = dict(g)
                    g2[(r, c)] = o
                    if dziala(n, g2):
                        rozwiazania.append((m, (r, c)))
        if rozwiazania:
            break
    return min(rozwiazania) if rozwiazania else None
```

1. stany "w przód", z których promień dochodzi do wyjścia

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(M\cdot L)$ | $O(N^2)$ |
| Podejście naiwne (dla każdej pary (zabranie, położenie) pełna symulacja) | $O(M\cdot N^2\cdot L)$ | – |

**Dlaczego tak:** Dla każdego z M luster: jeden tor w przód i wstecz, potem O(L) kandydatów weryfikowanych symulacją. Pamięć: tablica stanów (komórka, kierunek).

Zmienna *n*: N – bok ogrodu.

Dla n = 100 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁴ operacji, a podejście naiwne (dla każdej pary (zabranie, położenie) pełna symulacja) – ≈ 1,0·10⁶.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Przestawienie może zmieniać orientację lustra; zwracamy leksykograficznie najmniejszą parę.

## 10. Uwagi

Jako wynik wypisywana jest leksykograficznie najmniejsza para (od, do) spośród poprawnych.

## Pliki

- [`zad2.py`](zad2.py) – Python
- [`zad2.cpp`](zad2.cpp) – C++17
- [`zad2.ipynb`](zad2.ipynb) – notebook
- [`zad2.pdf`](zad2.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
