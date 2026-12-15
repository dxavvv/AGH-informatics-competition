# Zadanie 5: Wyrażenie
*Etap III, 2023/24*

## 1. Treść

Wyrażenie z liter $A..Z$ (samogłoski `AEIOUY`), operatorów $+$, $*$ ($*$ ma wyższy priorytet, oba lewostronne) i nawiasów. Wynik $a+b$: dla dwóch samogłosek mniejsza, dla dwóch spółgłosek większa, dla mieszanych – samogłoska. Wynik $a*b$: dla dwóch samogłosek większa, dla dwóch spółgłosek mniejsza, dla mieszanych – spółgłoska. Obliczyć wartość lub wypisać `ERROR` dla niepoprawnego wyrażenia.

**Przykłady:** `B+C+E=E`, `I*J*K=J`, `A+B*` $\Rightarrow$ `ERROR`.

## 2. Przykład

Wejście:
```
B+C+E
```
Wyjście:
```
E
```

## 3. Intuicja

Parser rekurencyjny: wyr→skl(+skl)*, skl→czyn(*czyn)*, czyn→litera|(wyr).

## 4. Algorytm

Parser rekurencyjny: $wyr\to skl(+skl)^*$, $skl\to czyn(*czyn)^*$, $czyn\to\text{litera}\mid(wyr)$. Błędem jest brak operandu, niedomknięty nawias, niedozwolony znak lub nieprzetworzony ogon napisu. Obliczamy wartości na bieżąco według tabeli.

## 5. Dlaczego to działa

Wartości liczymy wg tabeli samogłoska/spółgłoska na bieżąco, a błąd składni to każdy niedomknięty nawias lub brak operandu.

## 6. Przykład krok po kroku

B+C+E: B+C=max(B,C)=C (spółgłoski), C+E=samogłoska E ⇒ E.

## 7. Kod krok po kroku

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

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(|w|)$ | $O(|w|)$ |
| Podejście naiwne (ten sam parser rekurencyjny jest optymalny) | $O(|w|)$ | – |

**Dlaczego tak:** Jedno przejście parsera; pamięć na stos rekurencji (głębokość nawiasów).

Zmienna *n*: |w| – długość wyrażenia.

Dla n = 1000 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10³ operacji, a podejście naiwne (ten sam parser rekurencyjny jest optymalny) – ≈ 1,0·10³.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

ERROR dla A+B*, ((C*D), +A*G itp.; priorytet * nad +.

## Pliki

- [`zad5.py`](zad5.py) – Python
- [`zad5.cpp`](zad5.cpp) – C++17
- [`zad5.ipynb`](zad5.ipynb) – notebook
- [`zad5.pdf`](zad5.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
