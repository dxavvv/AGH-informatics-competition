# Zadanie 4: Tautologia
*Etap III, 2025/26*

## 1. Treść

Wyrażenia logiczne ze zmiennymi `A`–`F`, operatorami `!`, `\&`, `\^{}` (xor), `|` i nawiasami. Priorytety malejąco: negacja, koniunkcja, xor, alternatywa; negacja prawostronna, reszta lewostronna. Dla $N\le10$ wyrażeń odpowiedzieć `TAK`, jeśli jest tautologią, inaczej `NIE`.

## 2. Przykład

Wejście:
```
4
(A|!A)
A&B|!(A&B)
A&B|!(A)&((B))
((A^!A)&(B|!B))|(C&!C)
```
Wyjście:
```
TAK
TAK
NIE
TAK
```

## 3. Intuicja

Parser rekurencyjny odpowiadający gramatyce priorytetów; zmienne to pierwsze k liter.

## 4. Algorytm

Parser rekurencyjny odpowiadający gramatyce: $alt\to xor\,(|\,xor)^*$, $xor\to kon\,(\hat{}\,kon)^*$, $kon\to neg\,(\&\,neg)^*$, $neg\to !\,neg\mid(alt)\mid\text{zmienna}$. Zmienne to pierwsze $k$ liter alfabetu ($k$ = największa użyta litera). Sprawdzamy wszystkie $2^k\le64$ wartościowań.

## 5. Dlaczego to działa

Tautologia = prawda dla wszystkich wartościowań, a ich jest ≤64.

## 6. Przykład krok po kroku

(A|!A) jest prawdziwe dla A=0 i A=1 ⇒ TAK.

## 7. Kod krok po kroku

Parser rekurencyjny wyrażeń logicznych (priorytety: ! > & > ^ > |, negacja
prawostronna, reszta lewostronna). Sprawdzamy wszystkie wartościowania
zmiennych A.. (pierwsze k liter alfabetu).

### `parsuj`

```python
def parsuj(s):
    poz = 0

    def alt():
        nonlocal poz
        w = xor()
        while poz < len(s) and s[poz] == "|":
            poz += 1
            w = ("|", w, xor())
        return w

    def xor():
        nonlocal poz
        w = kon()
        while poz < len(s) and s[poz] == "^":
            poz += 1
            w = ("^", w, kon())
        return w

    def kon():
        nonlocal poz
        w = neg()
        while poz < len(s) and s[poz] == "&":
            poz += 1
            w = ("&", w, neg())
        return w

    def neg():
        nonlocal poz
        c = s[poz]
        if c == "!":
            poz += 1
            return ("!", neg())
        if c == "(":
            poz += 1
            w = alt()
            poz += 1  # ')'
            return w
        poz += 1
        return ("v", c)

    return alt()
```

### `licz`

```python
def licz(w, wart):
    t = w[0]
    if t == "v":
        return wart[w[1]]
    if t == "!":
        return not licz(w[1], wart)
    a, b = licz(w[1], wart), licz(w[2], wart)
    return {"&": a and b, "|": a or b, "^": a != b}[t]
```

### `tautologia`

```python
def tautologia(wyr):
    drzewo = parsuj(wyr)
    k = max(ord(c) for c in wyr if c.isalpha()) - ord("A") + 1
    zmienne = [chr(ord("A") + i) for i in range(k)]
    return all(licz(drzewo, dict(zip(zmienne, w))) for w in product([False, True], repeat=k))
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(2^k\cdot|w|)$ | $O(|w|)$ |
| Podejście naiwne (ten sam algorytm (nie ma lepszego: SAT jest NP-zupełny)) | $O(2^k\cdot|w|)$ | – |

**Dlaczego tak:** Wszystkie 2^k≤64 wartościowań, każde obliczane w O(|w|). Pamięć: stos parsera.

Zmienna *n*: k – liczba zmiennych (≤6).

Dla n = 6 (maksymalny rozmiar danych) rozwiązanie wykonuje 64 operacji, a podejście naiwne (ten sam algorytm (nie ma lepszego: SAT jest NP-zupełny)) – 64.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Negacja prawostronna (!!A); nawiasy zagnieżdżone; zmienne A–F.

## Pliki

- [`zad4.py`](zad4.py) – Python
- [`zad4.cpp`](zad4.cpp) – C++17
- [`zad4.ipynb`](zad4.ipynb) – notebook
- [`zad4.pdf`](zad4.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
