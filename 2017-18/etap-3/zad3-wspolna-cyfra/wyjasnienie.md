# Zadanie 3: Wspólna cyfra
*Etap III, 2017/18*

## Treść

Dany jest ciąg $N<10^6$ liczb $a_i<10^9$. Znaleźć długość najdłuższego spójnego fragmentu, którego wszystkie liczby mają wspólną cyfrę. Przykład: `12 24 9844 1490 2381 3 72`$\to 3$.

## Pomysł i algorytm

Dla każdej cyfry $d$ utrzymujemy długość bieżącej serii kolejnych liczb zawierających $d$ i aktualizujemy maksimum.

## Krok po kroku (przejście przez kod)

Najdłuższy spójny fragment liczb mających wspólną cyfrę. Dla każdej cyfry d
liczymy najdłuższą serię kolejnych liczb zawierających d; wynik = maksimum.
Wejście: opcjonalnie N, potem liczby (rozdzielone białymi znakami).

### `rozwiazanie`

```python
def rozwiazanie(liczby):
    najlepszy = 0
    biezace = [0] * 10
    for x in liczby:
        cyfry = set(x)
        for d in range(10):
            if str(d) in cyfry:
                biezace[d] += 1
                if biezace[d] > najlepszy:
                    najlepszy = biezace[d]
            else:
                biezace[d] = 0
    return najlepszy
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(10\cdot N)$.

## Przykład

Wejście:
```
7
12
24
9844
1490
2381
3
72
```
Wyjście:
```
3
```

## Uwagi

Wejście: opcjonalnie liczba N, a potem liczby (Python wykrywa N automatycznie; C++ oczekuje N).

## Pliki

- [`zad3.py`](zad3.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad3.cpp`](zad3.cpp) — rozwiązanie w C++17
- [`zad3.ipynb`](zad3.ipynb) — notebook z objaśnieniem krok po kroku
