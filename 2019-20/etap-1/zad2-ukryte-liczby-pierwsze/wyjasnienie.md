# Zadanie 2: Ukryte liczby pierwsze
*Etap I, 2019/20*

## 1. Treść

Tablica $R\times C$ ($\le7$) cyfr. Wybieramy po jednej cyfrze z każdego wiersza i sklejamy je w liczbę (zera wiodące dozwolone). Policzyć różne liczby pierwsze, które można tak otrzymać.

## 2. Przykład

Wejście:
```
3 4
5943
1728
3451
```
Wyjście:
```
11
```

## 3. Intuicja

Z każdego wiersza wybieramy cyfrę i sklejamy w liczbę o ≤7 cyfrach – wystarczy jedno sito.

## 4. Algorytm

Liczby mają co najwyżej 7 cyfr, więc sito Eratostenesa do $10^R$. Przeglądamy wszystkie $\le7^7=823543$ kombinacji (z unikalnych cyfr wierszy) i zliczamy różne liczby pierwsze (zbiór / tablica oznaczeń).

## 5. Dlaczego to działa

Zbiór (różnych) liczb pierwszych z kombinacji liczymy zbiorem/tablicą, więc duplikaty nie liczą się dwa razy.

## 6. Przykład krok po kroku

Wiersze {1,3},{7}: liczby 17 i 37 – obie pierwsze ⇒ 2.

## 7. Kod krok po kroku

Z każdego wiersza wybieramy jedną cyfrę; sklejone cyfry (z możliwymi
zerami wiodącymi) tworzą liczbę. Liczymy różne liczby pierwsze.
Kombinacji jest co najwyżej 7^7 = 823543; sito do 10^R.

### `rozwiazanie`

```python
def rozwiazanie(wiersze):
    r = len(wiersze)
    gran = 10 ** r
    sito = bytearray([1]) * gran
    sito[0:2] = b"\x00\x00"
    for i in range(2, int(gran ** 0.5) + 1):
        if sito[i]:
            sito[i * i::i] = bytearray(len(range(i * i, gran, i)))
    liczby = set()
    for kombinacja in product(*[sorted(set(w)) for w in wiersze]):
        x = int("".join(kombinacja))
        if sito[x]:
            liczby.add(x)
    return len(liczby)
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(7^R)$ | $O(10^R)$ |
| Podejście naiwne (sprawdzanie pierwszości każdej złożonej liczby dzieleniem) | $O(7^R\cdot\sqrt{10^R})$ | – |

**Dlaczego tak:** Co najwyżej 7⁷=823 543 kombinacji cyfr; sito Eratostenesa do 10^R (≤10⁷). Pamięć: tablica sita.

Zmienna *n*: R – liczba wierszy (≤7).

Dla n = 7 (maksymalny rozmiar danych) rozwiązanie wykonuje 128 operacji, a podejście naiwne (sprawdzanie pierwszości każdej złożonej liczby dzieleniem) – ≈ 4,1·10³ (liczone dla n = 12 w wykładniku).

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Zera wiodące dozwolone (np. 07=7 jest pierwsze), duplikaty cyfr w wierszu.

## Pliki

- [`zad2.py`](zad2.py) – Python
- [`zad2.cpp`](zad2.cpp) – C++17
- [`zad2.ipynb`](zad2.ipynb) – notebook
- [`zad2.pdf`](zad2.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
