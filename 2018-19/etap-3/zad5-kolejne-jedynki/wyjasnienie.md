# Zadanie 5: Kolejne jedynki
*Etap III, 2018/19*

## 1. Treść

Dla $n\le 2^{50}-1$ i $k\le 50$ znaleźć najmniejsze $m\ge n$, które w zapisie binarnym ma co najmniej $k$ kolejnych jedynek. Przykład: $5,2\to 6$.

## 2. Przykład

Wejście:
```
5 2
```
Wyjście:
```
6
```

## 3. Intuicja

Szukamy najmniejszego m≥n z serią k jedynek: ustawiamy serię i zerujemy niższe bity.

## 4. Algorytm

Jeśli $n$ już ma serię $k$ jedynek, wynik to $n$. W przeciwnym razie dla każdej pozycji $p$ ustawiamy bity $p..p+k-1$ na 1 i zerujemy niższe bity; spośród kandydatów $\ge n$ bierzemy minimum.

## 5. Dlaczego to działa

Najmniejsze m≥n z serią w pozycji p to (n|maska<<p) z wyzerowanymi bitami poniżej p; minimum po p.

## 6. Przykład krok po kroku

n=5 (101), k=2 ⇒ 6 (110).

## 7. Kod krok po kroku

Najmniejsze m >= n mające w zapisie binarnym k kolejnych jedynek. Jeśli n już
je ma, m = n. W przeciwnym razie dla każdej pozycji p serii: ustawiamy bity
p..p+k-1 na 1 i zerujemy niższe bity; bierzemy najmniejszy wynik.

### `ma_serie`

```python
def ma_serie(n, k):
    return "1" * k in bin(n)[2:]
```

### `rozwiazanie`

```python
def rozwiazanie(n, k):
    if ma_serie(n, k):
        return n
    maska0 = (1 << k) - 1
    najlepsze = None
    for p in range(0, n.bit_length() + k + 1):
        kand = ((n | (maska0 << p)) >> p) << p
        if kand >= n and (najlepsze is None or kand < najlepsze):
            najlepsze = kand
    return najlepsze
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(\log n)$ | $O(1)$ |
| Podejście naiwne (sprawdzanie kolejnych m≥n) | $O(2^{50})$ | – |

**Dlaczego tak:** Dla każdej pozycji p (≤50) jedna operacja bitowa. Pamięć stała.

Zmienna *n*: n ≤ 2^50.

Dla n = 1.1·10¹⁵ (maksymalny rozmiar danych) rozwiązanie wykonuje 50 operacji, a podejście naiwne (sprawdzanie kolejnych m≥n) – ≈ 1,1·10¹⁵.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

n już ma serię ⇒ n.

## Pliki

- [`zad5.py`](zad5.py) – Python
- [`zad5.cpp`](zad5.cpp) – C++17
- [`zad5.ipynb`](zad5.ipynb) – notebook
- [`zad5.pdf`](zad5.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
