# Zadanie 2: Zgodny sąsiad
*Etap I, 2023/24*

## 1. Treść

Liczby są zgodne, gdy dzielą się przez te same liczby pierwsze (mają ten sam zbiór dzielników pierwszych), np. $(6,24)$, $(40,50)$. Ciąg: $A_{n+1}=(3A_n)\bmod53$. Tablica $N\times N$ ($N\le1000$) jest wypełniona wierszami wyrazami ciągu, $A_1\in[1,100]$. Policzyć pola mające co najmniej jednego zgodnego sąsiada (4 kierunki).

**Przykład:** $N=4$, $A_1=9$ $\Rightarrow$ `4`.

## 2. Przykład

Wejście:
```
4
9
```
Wyjście:
```
4
```

## 3. Intuicja

Dwie liczby są zgodne, gdy mają ten sam zbiór dzielników pierwszych – kodujemy go 25-bitową maską i porównujemy maski.

## 4. Algorytm

Każdej wartości przypisujemy maskę bitową jej dzielników pierwszych ($\le100$; 25 liczb pierwszych). Zgodność to równość masek (zero ma osobny kod, bo dzieli się przez wszystkie). Generujemy tablicę i dla każdego pola porównujemy maski z czterema sąsiadami.

## 5. Dlaczego to działa

Równość zbiorów to równość masek; zero ma osobny kod, bo dzieli się przez każdą liczbę pierwszą.

## 6. Przykład krok po kroku

6 (2,3) i 24 (2,3) – maski równe ⇒ zgodne; 40 (2,5) i 50 (2,5) – zgodne.

## 7. Kod krok po kroku

Liczby są zgodne, gdy mają ten sam zbiór dzielników pierwszych. Zbiór
kodujemy maską bitową (0 ma osobny kod -1: dzieli się przez wszystkie liczby pierwsze).

### `kod`

```python
def kod(x):
    if x == 0:
        return -1
    m = 0
    for i, p in enumerate(PIERWSZE):
        if x % p == 0:
            m |= 1 << i
    return m
```

### `rozwiazanie`

```python
def rozwiazanie(n, a1):
    kody = {}
    t = []
    a = a1
    for _ in range(n * n):
        t.append(kody.setdefault(a, kod(a)))
        a = (3 * a) % 53
    wynik = 0
    for i in range(n):
        for j in range(n):
            c = t[i * n + j]
            if ((j > 0 and t[i * n + j - 1] == c) or (j < n - 1 and t[i * n + j + 1] == c)
                    or (i > 0 and t[(i - 1) * n + j] == c) or (i < n - 1 and t[(i + 1) * n + j] == c)):
                wynik += 1
    return wynik
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N^2)$ | $O(N^2)$ |
| Podejście naiwne (porównywanie dzielników pierwszych dla każdej pary sąsiadów od zera) | $O(N^2\cdot\sqrt{100})$ | – |

**Dlaczego tak:** Maska dzielników dla 100 wartości liczona raz; potem każde z N² pól porównujemy z 4 sąsiadami w O(1). Pamięć: tablica N×N.

Zmienna *n*: N – bok tablicy.

Dla n = 1000 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁶ operacji, a podejście naiwne (porównywanie dzielników pierwszych dla każdej pary sąsiadów od zera) – ≈ 1,0·10⁶.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Wartość 0; krawędzie tablicy; wartości w ciągu mod 53 mieszczą się w 0..52.

## Pliki

- [`zad2.py`](zad2.py) – Python
- [`zad2.cpp`](zad2.cpp) – C++17
- [`zad2.ipynb`](zad2.ipynb) – notebook
- [`zad2.pdf`](zad2.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
