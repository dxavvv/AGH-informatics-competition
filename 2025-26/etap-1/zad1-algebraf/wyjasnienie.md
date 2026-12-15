# Zadanie 1: Algebraf
*Etap I, 2025/26*

## Treść

Algebraf to łamigłówka arytmetyczna, w której cyfry zastąpiono literami $A,B,\dots$ (różne litery – różne cyfry). Dane jest $N\le10$ równań postaci `ARG1+ARG2=WYNIK`. Cyfry są niezerowe, liter jest co najwyżej 9. Należy wypisać cyfry odpowiadające kolejnym literom alfabetu lub `BRAK`, gdy rozwiązanie nie jest jednoznaczne.

**Przykład:** `ABC+DEF=EGH`, `BCF+FBH=IFE`, `AAA+BBB=CCC` $\Rightarrow$ `123456798`.

## Pomysł i algorytm

- Każde równanie zapisujemy jako $\sum_\ell w_\ell\cdot c_\ell=0$, gdzie $w_\ell$ to suma potęg 10 przy literze $\ell$ w argumentach minus w wyniku.
- Przeszukiwanie z nawrotami: litery po kolei dostają różne cyfry $1..9$; w liściu sprawdzamy wszystkie równania.
- Zliczamy rozwiązania; po znalezieniu drugiego przerywamy. Dokładnie jedno $\Rightarrow$ wypisujemy je, inaczej `BRAK`.

## Krok po kroku (przejście przez kod)

Rozwiązujemy łamigłówkę, w której litery zastępują cyfry 1-9 (różne litery
to różne cyfry). Przeszukujemy wszystkie przypisania z nawrotami.

### `rozwiazanie`

```python
def rozwiazanie(rownania):
    # Litery to A..max; każde równanie sprowadzamy do sumy współczynników = 0.
    maks = max(ord(c) for r in rownania for c in r if c.isalpha()) - ord("A") + 1
    wsp = []
    for r in rownania:
        a, reszta = r.split("+")
        b, w = reszta.split("=")
        t = [0] * maks
        for slowo, znak in ((a, 1), (b, 1), (w, -1)):
            for p, c in enumerate(reversed(slowo)):
                t[ord(c) - 65] += znak * 10 ** p
        wsp.append(t)
    wyniki = []

    def dfs(i, uzyte, cyfry):
        if len(wyniki) > 1:
            return
        if i == maks:
            if all(sum(t[k] * cyfry[k] for k in range(maks)) == 0 for t in wsp):
                wyniki.append(cyfry[:])
            return
        for d in range(1, 10):
            if not uzyte >> d & 1:
                cyfry.append(d)
                dfs(i + 1, uzyte | 1 << d, cyfry)
                cyfry.pop()

    dfs(0, 0, [])
    return "".join(map(str, wyniki[0])) if len(wyniki) == 1 else "BRAK"
```

1. Litery to A..max; każde równanie sprowadzamy do sumy współczynników = 0.

**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Co najwyżej $9!=362880$ przypisań, każde sprawdzane w $O(N\cdot 9)$.

## Przykład

Wejście:
```
3
ABC+DEF=EGH
BCF+FBH=IFE
AAA+BBB=CCC
```
Wyjście:
```
123456798
```

## Pliki

- [`zad1.py`](zad1.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad1.cpp`](zad1.cpp) — rozwiązanie w C++17
- [`zad1.ipynb`](zad1.ipynb) — notebook z objaśnieniem krok po kroku
