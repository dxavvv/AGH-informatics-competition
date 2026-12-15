# Zadanie 5: Wyrażenie
*Etap III, 2023/24*

## Treść

Wyrażenie z liter $A..Z$ (samogłoski `AEIOUY`), operatorów $+$, $*$ ($*$ ma wyższy priorytet, oba lewostronne) i nawiasów. Wynik $a+b$: dla dwóch samogłosek mniejsza, dla dwóch spółgłosek większa, dla mieszanych – samogłoska. Wynik $a*b$: dla dwóch samogłosek większa, dla dwóch spółgłosek mniejsza, dla mieszanych – spółgłoska. Obliczyć wartość lub wypisać `ERROR` dla niepoprawnego wyrażenia.

**Przykłady:** `B+C+E=E`, `I*J*K=J`, `A+B*` $\Rightarrow$ `ERROR`.

## Pomysł i algorytm

Parser rekurencyjny: $wyr\to skl(+skl)^*$, $skl\to czyn(*czyn)^*$, $czyn\to\text{litera}\mid(wyr)$. Błędem jest brak operandu, niedomknięty nawias, niedozwolony znak lub nieprzetworzony ogon napisu. Obliczamy wartości na bieżąco według tabeli.

## Krok po kroku (przejście przez kod)

Wyrażenie z liter A-Z, operatorów +, * (* ma wyższy priorytet, oba
lewostronne) i nawiasów. Wartość operatorów zależy od tego, czy argumenty
to samogłoski (AEIOUY) czy spółgłoski. Niepoprawne składniowo -> ERROR.

### `plus`

```python
def plus(a, b):
    if a in SAM and b in SAM:
        return min(a, b)
    if a in SAM:
        return a
    if b in SAM:
        return b
    return max(a, b)
```


### `razy`

```python
def razy(a, b):
    if a in SAM and b in SAM:
        return max(a, b)
    if a in SAM:
        return b
    if b in SAM:
        return a
    return min(a, b)
```


### `oblicz`

```python
def oblicz(s):
    poz = 0

    def wyrazenie():
        nonlocal poz
        w = skladnik()
        while poz < len(s) and s[poz] == "+":
            poz += 1
            w = plus(w, skladnik())
        return w

    def skladnik():
        nonlocal poz
        w = czynnik()
        while poz < len(s) and s[poz] == "*":
            poz += 1
            w = razy(w, czynnik())
        return w

    def czynnik():
        nonlocal poz
        if poz >= len(s):
            raise Blad
        c = s[poz]
        if c == "(":
            poz += 1
            w = wyrazenie()
            if poz >= len(s) or s[poz] != ")":
                raise Blad
            poz += 1
            return w
        if "A" <= c <= "Z":
            poz += 1
            return c
        raise Blad

    w = wyrazenie()
    if poz != len(s):
        raise Blad
    return w
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(|w|)$.

## Przykład

Wejście:
```
B+C+E
```
Wyjście:
```
E
```

## Pliki

- [`zad5.py`](zad5.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad5.cpp`](zad5.cpp) — rozwiązanie w C++17
- [`zad5.ipynb`](zad5.ipynb) — notebook z objaśnieniem krok po kroku
