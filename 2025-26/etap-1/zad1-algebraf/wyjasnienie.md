# Zadanie 1: Algebraf
*Etap I, 2025/26*

## 1. Treść

Algebraf to łamigłówka arytmetyczna, w której cyfry zastąpiono literami $A,B,\dots$ (różne litery – różne cyfry). Dane jest $N\le10$ równań postaci `ARG1+ARG2=WYNIK`. Cyfry są niezerowe, liter jest co najwyżej 9. Należy wypisać cyfry odpowiadające kolejnym literom alfabetu lub `BRAK`, gdy rozwiązanie nie jest jednoznaczne.

**Przykład:** `ABC+DEF=EGH`, `BCF+FBH=IFE`, `AAA+BBB=CCC` $\Rightarrow$ `123456798`.

## 2. Przykład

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

## 3. Intuicja

Równanie literowe to liniowe równanie na cyfry: suma współczynników·cyfr=0. Cyfry są różne i niezerowe, więc przestrzeń to permutacje 9 cyfr.

## 4. Algorytm

- Każde równanie zapisujemy jako $\sum_\ell w_\ell\cdot c_\ell=0$, gdzie $w_\ell$ to suma potęg 10 przy literze $\ell$ w argumentach minus w wyniku.
- Przeszukiwanie z nawrotami: litery po kolei dostają różne cyfry $1..9$; w liściu sprawdzamy wszystkie równania.
- Zliczamy rozwiązania; po znalezieniu drugiego przerywamy. Dokładnie jedno $\Rightarrow$ wypisujemy je, inaczej `BRAK`.

## 5. Dlaczego to działa

Przeszukiwanie z nawrotami odwiedza wszystkie przypisania różnych cyfr 1..9 literom; zliczamy rozwiązania i przerywamy po drugim, co jednoznacznie rozstrzyga o jedyności.

## 6. Przykład krok po kroku

Dla ABC+DEF=EGH i pozostałych równań jedyne rozwiązanie to A…I=1,2,3,4,5,6,7,9,8, czyli „123456798”.

## 7. Kod krok po kroku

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

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(9!\cdot N\cdot 9)$ | $O(9)$ |
| Podejście naiwne (przypisanie dowolnych cyfr 0–9 literom bez wiedzy o strukturze: 9^9) | $O(9^9)$ | – |

**Dlaczego tak:** Co najwyżej 9! = 362 880 permutacji cyfr, a każdą sprawdzamy w O(N·9) (N≤10 równań). To stała liczba operacji, ale duża. Pamięć: stos rekurencji o głębokości 9.

Zmienna *n*: liczba liter (≤9).

Dla n = 9 (maksymalny rozmiar danych) rozwiązanie wykonuje 729 operacji, a podejście naiwne (przypisanie dowolnych cyfr 0–9 literom bez wiedzy o strukturze: 9^9) – ≈ 5,4·10⁸ (liczone dla n = 29 w wykładniku).

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Mniej niż 9 liter; wiele rozwiązań ⇒ BRAK; brak rozwiązania ⇒ BRAK; cyfra 0 jest wykluczona.

## Pliki

- [`zad1.py`](zad1.py) – Python
- [`zad1.cpp`](zad1.cpp) – C++17
- [`zad1.ipynb`](zad1.ipynb) – notebook
- [`zad1.pdf`](zad1.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
