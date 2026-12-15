# Zadanie 6: Dekompresja
*Etap III, 2018/19*

## Treść

Napis skompresowany zawiera fragmenty `[DX]`, gdzie $D$ to cyfra, a $X$ napis (może zawierać zagnieżdżone nawiasy), oznaczające $D$ powtórzeń $X$. Rozpakować napis. Przykład: `c[6ab]c`$\to$`cababababababc`.

## Pomysł i algorytm

Rekurencyjny parser: sekwencja do napotkania `]`; po `[` czytamy cyfrę, rekurencyjnie sekwencję i powielamy ją.

## Krok po kroku (przejście przez kod)

Kompresja: [DX] = D powtórzeń X (D to cyfra, X może zawierać zagnieżdżone [..]).
Rekurencyjny parser.

### `dekompresuj`

```python
def dekompresuj(s):
    poz = 0

    def sekwencja():
        nonlocal poz
        wynik = []
        while poz < len(s) and s[poz] != "]":
            if s[poz] == "[":
                poz += 1
                d = int(s[poz])
                poz += 1
                wynik.append(sekwencja() * d)
                poz += 1  # ']'
            else:
                wynik.append(s[poz])
                poz += 1
        return "".join(wynik)

    return sekwencja()
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Liniowa względem długości wyniku.

## Przykład

Wejście:
```
c[2[3ab]]c
```
Wyjście:
```
cababababababc
```

## Pliki

- [`zad6.py`](zad6.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad6.cpp`](zad6.cpp) — rozwiązanie w C++17
- [`zad6.ipynb`](zad6.ipynb) — notebook z objaśnieniem krok po kroku
