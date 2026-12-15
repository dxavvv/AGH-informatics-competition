# Zadanie 5: The OR Game
*Etap III, 2020/21*

## Treść

Dane są różne liczby $T_1,\dots,T_N$ ($N\le 20$) i liczba $G\le 10^9$. Jaka jest najmniejsza liczba elementów, które trzeba usunąć, by $G$ nie dało się uzyskać jako alternatywa (OR) niepustego podzbioru? Przykład: $G=7$, $T=\{1,2,4,7,8\}\to 2$.

## Pomysł i algorytm

Do alternatywy dających $G$ mogą wejść tylko elementy będące podmaskami $G$. Aby $G$ było nieosiągalne, wystarczy (i trzeba) wyeliminować pewien bit $G$: usuwamy wszystkie użyteczne elementy zawierające ten bit. Wynik to minimum po bitach $G$ z liczby takich elementów.

## Krok po kroku (przejście przez kod)

G jest osiągalne wtedy i tylko wtedy, gdy alternatywa wszystkich elementów
będących podmaskami G (t & ~G == 0) daje G. Żeby to zepsuć, wystarczy usunąć
wszystkie takie elementy zawierające jakiś bit G; wybieramy bit minimalizujący
liczbę usuwanych elementów (0, jeśli któryś bit nie jest pokryty).

### `rozwiazanie`

```python
def rozwiazanie(g, t):
    uzyteczne = [x for x in t if x & ~g == 0]
    bity = [b for b in range(g.bit_length()) if g >> b & 1]
    return min(sum(1 for x in uzyteczne if x >> b & 1) for b in bity)
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(N\log G)$.

## Przykład

Wejście:
```
5 7
1 2 4 7 8
```
Wyjście:
```
2
```

## Pliki

- [`zad5.py`](zad5.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad5.cpp`](zad5.cpp) — rozwiązanie w C++17
- [`zad5.ipynb`](zad5.ipynb) — notebook z objaśnieniem krok po kroku
