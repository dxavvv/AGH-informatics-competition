# Zadanie 2: Square flips
*Etap I, 2024/25*

## Treść

Mamy $n$ klocków ($n\le10^5$) opisanych napisem z `b`/`w`. W jednym kroku odwracamy $K$ kolejnych klocków. Wyznaczyć minimalną liczbę kroków, po których wszystkie klocki są białe, lub $-1$.

**Przykład:** `8 3 bbbwbwwb` $\Rightarrow$ `3`.

## Pomysł i algorytm

- Najlewszy czarny klocek $i$ można poprawić tylko odwróceniem okna zaczynającego się w $i$, więc jest to ruch wymuszony (zachłannie).
- Jeśli $i+K>n$, odpowiedź to $-1$.
- Aby nie odwracać okien fizycznie, utrzymujemy parzystość liczby odwróceń obejmujących bieżący klocek i tablicę różnicową zakończeń okien.

## Krok po kroku (przejście przez kod)

Zachłannie od lewej: jeśli klocek i jest czarny, musimy odwrócić okno
[i, i+K). Stan odwróceń śledzimy tablicą różnicową. Jeśli okno nie mieści
się w ciągu -> -1.

### `rozwiazanie`

```python
def rozwiazanie(n, k, s):
    koniec = [0] * (n + 1)  # koniec[i] = 1, gdy w i kończy się wpływ jednego odwrócenia
    aktywne = 0             # parzystość liczby odwróceń obejmujących bieżący klocek
    kroki = 0
    for i in range(n):
        aktywne ^= koniec[i]
        kolor_czarny = (s[i] == "b") ^ aktywne
        if kolor_czarny:
            if i + k > n:
                return -1
            kroki += 1
            aktywne ^= 1
            koniec[i + k] ^= 1
    return kroki
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Czas i pamięć $O(n)$.

## Przykład

Wejście:
```
8 3
bbbwbwwb
```
Wyjście:
```
3
```

## Pliki

- [`zad2.py`](zad2.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad2.cpp`](zad2.cpp) — rozwiązanie w C++17
- [`zad2.ipynb`](zad2.ipynb) — notebook z objaśnieniem krok po kroku
