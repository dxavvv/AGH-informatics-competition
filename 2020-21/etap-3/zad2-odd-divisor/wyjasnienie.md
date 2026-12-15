# Zadanie 2: Odd Divisor
*Etap III, 2020/21*

## 1. Treść

Niech $f(x)$ oznacza największy nieparzysty dzielnik $x$. Obliczyć $\sum_{x=1}^{N} f(x)$ dla $N\le 10^9$. Przykład: $7\to 21$.

## 2. Przykład

Wejście:
```
7
```
Wyjście:
```
21
```

## 3. Intuicja

f(2y)=f(y), a dla nieparzystych f(x)=x. Suma nieparzystych ≤N to m².

## 4. Algorytm

Dla nieparzystych $f(x)=x$, dla parzystych $f(2y)=f(y)$. Suma nieparzystych $\le N$ to $m^2$, gdzie $m=\lceil N/2\rceil$. Stąd $S(N)=m^2+S(\lfloor N/2\rfloor)$.

## 5. Dlaczego to działa

S(N)=Σ_{x≤N, nieparzyste}x + S(⌊N/2⌋) = ⌈N/2⌉² + S(⌊N/2⌋).

## 6. Przykład krok po kroku

N=7: 16+S(3)=16+4+S(1)=16+4+1=21.

## 7. Kod krok po kroku

f(x) = największy nieparzysty dzielnik x. Dla nieparzystych f(x) = x, dla
parzystych f(2y) = f(y). Stąd S(N) = (liczba nieparzystych <= N)^2 + S(N//2).

### `rozwiazanie`

```python
def rozwiazanie(n):
    suma = 0
    while n:
        m = (n + 1) // 2  # nieparzyste 1,3,...: suma = m^2
        suma += m * m
        n //= 2
    return suma
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(\log N)$ | $O(1)$ |
| Podejście naiwne (sumowanie f(x) dla każdego x≤N (dzielenie przez 2)) | $O(N\log N)$ | – |

**Dlaczego tak:** N dzielimy przez 2 w każdym kroku. Pamięć stała.

Zmienna *n*: N ≤ 10^9.

Dla n = 10⁹ (maksymalny rozmiar danych) rozwiązanie wykonuje 30 operacji, a podejście naiwne (sumowanie f(x) dla każdego x≤N (dzielenie przez 2)) – ≈ 1,0·10⁹.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

N=1 ⇒ 1.

## Pliki

- [`zad2.py`](zad2.py) – Python
- [`zad2.cpp`](zad2.cpp) – C++17
- [`zad2.ipynb`](zad2.ipynb) – notebook
- [`zad2.pdf`](zad2.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
