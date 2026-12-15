# Zadanie 4: Ring
*Etap III, 2020/21*

## 1. Treść

Dany jest napis $s$ długości $n\ge 3$; nieskończenie okresowo $t=sss\dots$ Wybieramy przesunięcie $o\ge 0$ i liczbę pierwszą $p<n$ i budujemy napis $t[o],t[o+p],\dots,t[o+(n-1)p]$. Wypisać leksykograficznie najmniejszy możliwy. Przykład: `cba`$\to$`abc`.

## 2. Przykład

Wejście:
```
cba
```
Wyjście:
```
abc
```

## 3. Intuicja

Okresowość: indeksy liczymy mod n; istotne tylko o∈[0,n) i p pierwsze <n.

## 4. Algorytm

Indeksy liczymy modulo $n$ (okres), więc istotne są $o\in[0,n)$ i $p$ pierwsze $<n$. Przeglądamy wszystkie pary i bierzemy minimum.

## 5. Dlaczego to działa

Przeglądamy wszystkie pary (o,p), więc znajdziemy najmniejszy leksykograficznie.

## 6. Przykład krok po kroku

„cba”: p=2 (jedyna pierwsza <3), o=2 ⇒ t[2],t[4 mod 3=1],t[6 mod 3=0]=a,b,c ⇒ „abc”.

## 7. Kod krok po kroku

String t = s s s ...; wybieramy przesunięcie o i pierwszy krok p < n.
Wynik: t[o], t[o+p], ..., t[o+(n-1)p]; indeksy mod n (okres n). Przeglądamy
wszystkie (o, p) i bierzemy najmniejszy leksykograficznie napis.

### `pierwsza`

```python
def pierwsza(p):
    return p > 1 and all(p % d for d in range(2, int(p ** 0.5) + 1))
```

### `rozwiazanie`

```python
def rozwiazanie(s):
    n = len(s)
    kroki = [p for p in range(2, n) if pierwsza(p)]
    return min("".join(s[(o + i * p) % n] for i in range(n)) for o in range(n) for p in kroki)
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(n^2\cdot\pi(n))$ | $O(n)$ |
| Podejście naiwne (ten sam algorytm) | $O(n^3/\log n)$ | – |

**Dlaczego tak:** n przesunięć × π(n) kroków pierwszych × n znaków. Pamięć: jeden kandydat.

Zmienna *n*: n – długość napisu.

Dla n = 1000 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁹ operacji, a podejście naiwne (ten sam algorytm) – ≈ 1,0·10⁹.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

n=3 ⇒ jedyny krok p=2.

## Pliki

- [`zad4.py`](zad4.py) – Python
- [`zad4.cpp`](zad4.cpp) – C++17
- [`zad4.ipynb`](zad4.ipynb) – notebook
- [`zad4.pdf`](zad4.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
