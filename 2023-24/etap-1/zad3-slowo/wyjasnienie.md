# Zadanie 3: Słowo
*Etap I, 2023/24*

## 1. Treść

Słowo z małych liter ($3\le N\le100$) tniemy na co najmniej dwa kawałki, z których każdy zawiera samogłoskę. Policzyć liczbę sposobów cięcia. Przyjęto samogłoski `a,e,i,o,u,y`.

**Przykład:** `ocena` $\Rightarrow$ `8`.

## 2. Przykład

Wejście:
```
ocena
```
Wyjście:
```
8
```

## 3. Intuicja

f[i] = liczba podziałów prefiksu na kawałki z samogłoską. Ostatni kawałek to s[j..i), musi mieć samogłoskę.

## 4. Algorytm

DP: $f[i]$ – liczba podziałów prefiksu długości $i$ na kawałki z samogłoską, $f[0]=1$, $f[i]=\sum_{j<i,\ s[j..i)\text{ ma samogłoskę}}f[j]$. Wynik $f[N]-1$ (odejmujemy podział na jeden kawałek). Wyniki sięgają $2^{98}$: w C++ `unsigned __int128`.

## 5. Dlaczego to działa

Każdy podział ma jednoznaczny ostatni kawałek, więc f[i] sumuje po j rozłącznie; odejmujemy podział na 1 kawałek.

## 6. Przykład krok po kroku

Słowo „kota” (samogłoski o, a): cięcie musi oddzielić „o” od „a”, a pierwszy kawałek musi zawierać „o”: ko|ta i kot|a. Nie działa k|ota (kawałek „k” bez samogłoski) ani ko|t|a. Wynik 2.

## 7. Kod krok po kroku

Liczba podziałów słowa na >= 2 kawałki, z których każdy ma samogłoskę.
Samogłoski: a, e, i, o, u, y (jak w języku polskim).

### `rozwiazanie`

```python
def rozwiazanie(s):
    n = len(s)
    f = [0] * (n + 1)  # f[i] = liczba podziałów prefiksu długości i
    f[0] = 1
    for i in range(1, n + 1):
        for j in range(i):
            if any(c in SAMOGLOSKI for c in s[j:i]):
                f[i] += f[j]
    return f[n] - 1  # odejmujemy "podział" na jeden kawałek
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N^2)$ | $O(N)$ |
| Podejście naiwne (wszystkie 2^(N−1) cięć) | $O(2^N\cdot N)$ | – |

**Dlaczego tak:** Dla każdego i sumujemy po j<i – O(N²) (da się O(N) sumami prefiksowymi). Pamięć: tablica f długości N+1 (wartości do 2^98 – 128-bitowe).

Zmienna *n*: N – długość słowa.

Dla n = 100 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁴ operacji, a podejście naiwne (wszystkie 2^(N−1) cięć) – ≈ 1,3·10³².

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Samogłoski a,e,i,o,u,y; liczby do 2^98 (unsigned __int128 w C++).

## 10. Uwagi

Samogłoski to a, e, i, o, u, y (przyjęta interpretacja treści).

## Pliki

- [`zad3.py`](zad3.py) – Python
- [`zad3.cpp`](zad3.cpp) – C++17
- [`zad3.ipynb`](zad3.ipynb) – notebook
- [`zad3.pdf`](zad3.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
