# Zadanie 1: Ostatnia niezerowa cyfra silni
*Etap III, 2018/19*

## 1. Treść

Dla $0\le n<10^{10}$ podać ostatnią niezerową cyfrę $n!$. Przykład: $10\to 8$.

## 2. Przykład

Wejście:
```
10
```
Wyjście:
```
8
```

## 3. Intuicja

n!=10^b·m; ostatnia niezerowa cyfra to parzysta cyfra o m mod 5.

## 4. Algorytm

Niech $n!=10^b m$, $b=\sum_k\lfloor n/5^k\rfloor$. Dla $n\ge 2$ liczba $m$ jest parzysta, więc wystarczy znać $m \bmod 5$: $m\equiv H(n)\cdot 3^{b}\pmod 5$, gdzie $H(n)=(-1)^{\lfloor n/5\rfloor}(n \bmod 5)!\,H(\lfloor n/5\rfloor)$ (twierdzenie Wilsona). Cyfra to jedyna parzysta cyfra o tej reszcie mod 5.

## 5. Dlaczego to działa

m mod 5 = H(n)·3^b; H(n) liczymy z twierdzenia Wilsona (−1)^{⌊n/5⌋}(n mod 5)!·H(⌊n/5⌋).

## 6. Przykład krok po kroku

n=10: 10!=3628800 ⇒ ostatnia niezerowa cyfra 8.

## 7. Kod krok po kroku

n! = 10^b * m, b = v5(n!). Dla n >= 2 m jest parzyste, więc wystarczy m mod 5.
m mod 5 = H(n) * 3^b (3 = 2^{-1} mod 5), gdzie H(n) = (n!/5^b) mod 5 spełnia
H(n) = (-1)^{n//5} * (n mod 5)! * H(n//5). Cyfra = parzysta liczba o tej reszcie mod 5.

### `rozwiazanie`

```python
def rozwiazanie(n):
    if n < 2:
        return 1
    h, k = 1, n
    while k:
        h = h * SILNIA[k % 5] * (-1 if (k // 5) % 2 else 1) % 5
        k //= 5
    b, k = 0, n
    while k:
        k //= 5
        b += k
    r = h * pow(3, b, 5) % 5
    return r if r % 2 == 0 else r + 5
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(\log n)$ | $O(1)$ |
| Podejście naiwne (liczenie n! i obcinanie zer) | $O(n\cdot\text{(wielkie liczby)})$ | – |

**Dlaczego tak:** Sumowanie ⌊n/5^k⌋ i rekurencja H(n) – log₅ n kroków. Pamięć stała.

Zmienna *n*: n < 10^10.

Dla n = 10¹⁰ (maksymalny rozmiar danych) rozwiązanie wykonuje 33 operacji, a podejście naiwne (liczenie n! i obcinanie zer) – ≈ 1,0·10²⁰.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

n<2 ⇒ 1.

## Pliki

- [`zad1.py`](zad1.py) – Python
- [`zad1.cpp`](zad1.cpp) – C++17
- [`zad1.ipynb`](zad1.ipynb) – notebook
- [`zad1.pdf`](zad1.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
