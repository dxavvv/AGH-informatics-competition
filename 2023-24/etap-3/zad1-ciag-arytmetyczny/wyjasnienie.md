# Zadanie 1: Ciąg arytmetyczny
*Etap III, 2023/24*

## 1. Treść

Dany jest ciąg $N\le100$ liczb wymiernych (ułamki nieskracalne) będących kolejnymi wyrazami ciągu arytmetycznego, z którego usunięto wyrazy z wnętrza. Odtworzyć usunięte wyrazy tak, by ciąg miał jak najmniej wyrazów.

**Przykład:** `1/2, 3/5, 4/5, 9/10, 11/10, 7/5` $\Rightarrow$ 4 wyrazy: `7/10, 1/1, 6/5, 13/10`.

## 2. Przykład

Wejście:
```
6
1 2
3 5
4 5
9 10
11 10
7 5
```
Wyjście:
```
4
7 10
1 1
6 5
13 10
```

## 3. Intuicja

Im większa różnica d, tym mniej wyrazów; d musi dzielić każdą różnicę kolejnych danych wyrazów.

## 4. Algorytm

Różnica $d$ ciągu dzieli każdą różnicę kolejnych danych wyrazów, a im większe $d$, tym mniej wyrazów. Zatem $d$ to NWD ułamków $|a_{i+1}-a_i|$ (pomijamy zerowe), liczone iteracyjnie wzorem $\gcd(p/q,\,r/s)=\gcd(p,r)/\operatorname{lcm}(q,s)$ dla ułamków nieskracalnych. Między $a_i$ i $a_{i+1}$ wstawiamy $|a_{i+1}-a_i|/d-1$ wyrazów $a_i+jd$ (lub $a_i-jd$). Ciąg stały: brak wstawień. Python używa `Fraction`; C++ ułamków w `__int128`.

## 5. Dlaczego to działa

d=NWD(różnic) jest największą możliwą, więc daje minimalną liczbę wyrazów.

## 6. Przykład krok po kroku

1/2,3/5,4/5,9/10,11/10,7/5: d=1/10 ⇒ uzupełniamy 7/10,1,6/5,13/10 (4 wyrazy).

## 7. Kod krok po kroku

Odtwarzamy usunięte wyrazy ciągu arytmetycznego o jak najmniejszej liczbie
wyrazów, czyli o największej różnicy d. Każda różnica kolejnych danych wyrazów
jest wielokrotnością d, więc d = NWD wszystkich różnic (NWD ułamków:
gcd(p/q, r/s) = gcd(p,r) / lcm(q,s) dla ułamków nieskracalnych).

### `lcm`

```python
def lcm(a, b):
    return a // gcd(a, b) * b
```

### `rozwiazanie`

```python
def rozwiazanie(a):
    roznice = [a[i + 1] - a[i] for i in range(len(a) - 1)]
    niezerowe = [abs(x) for x in roznice if x != 0]
    if not niezerowe:
        return []  # ciąg stały: nic nie trzeba dodawać
    g = niezerowe[0]
    for x in niezerowe[1:]:
        g = Fraction(gcd(g.numerator, x.numerator), lcm(g.denominator, x.denominator))
    wynik = []
    for i, r in enumerate(roznice):
        k = abs(r) // g - 1  # liczba wstawionych wyrazów między a[i] i a[i+1]
        krok = g if r > 0 else -g
        wynik.extend(a[i] + j * krok for j in range(1, int(k) + 1))
    return wynik
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N)$ | $O(N)$ |
| Podejście naiwne (próbowanie wszystkich różnic d) | $O(N\cdot D)$ | – |

**Dlaczego tak:** N−1 różnic, NWD ułamków, potem wstawianie wyrazów. Pamięć: wynik.

Zmienna *n*: N – liczba wyrazów.

Dla n = 100 (maksymalny rozmiar danych) rozwiązanie wykonuje 100 operacji, a podejście naiwne (próbowanie wszystkich różnic d) – ≈ 1,0·10⁴.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Ciąg stały (brak wstawień); NWD ułamków: gcd(p/q,r/s)=gcd(p,r)/lcm(q,s).

## Pliki

- [`zad1.py`](zad1.py) – Python
- [`zad1.cpp`](zad1.cpp) – C++17
- [`zad1.ipynb`](zad1.ipynb) – notebook
- [`zad1.pdf`](zad1.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
