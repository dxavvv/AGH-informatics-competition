# Zadanie 3: Skok
*Etap III, 2024/25*

## 1. Treść

Poprzeczkę można ustawić na wysokość $1..H$ ($150\le H\le250$); zawodnik ma co najwyżej $N<20$ nieudanych prób (zrzutek). Wyznaczyć minimalną liczbę skoków w najgorszym przypadku potrzebną do ustalenia maksymalnej pokonywalnej wysokości.

**Przykład:** `200 2` $\Rightarrow$ `20`.

## 2. Przykład

Wejście:
```
200 2
```
Wyjście:
```
20
```

## 3. Intuicja

Klasyczne „jajka i piętra”: f(m,e)=f(m−1,e)+f(m−1,e−1)+1.

## 4. Algorytm

To klasyczne zadanie o jajkach i piętrach. Niech $f(m,e)$ to liczba wysokości, które można rozróżnić $m$ skokami przy $e$ zrzutkach: $f(m,e)=f(m-1,e)+f(m-1,e-1)+1$, $f(0,\cdot)=f(\cdot,0)=0$. Szukamy najmniejszego $m$ z $f(m,N)\ge H$. Dla $N=2$: $m(m+1)/2\ge200\Rightarrow m=20$.

## 5. Dlaczego to działa

Pierwszy skok dzieli zbiór wysokości na dwie części: przeskoczył (e zrzutek zostaje) lub zrzucił (e−1); liczba rozróżnialnych wysokości to suma obu plus 1.

## 6. Przykład krok po kroku

H=200, N=2: m(m+1)/2≥200 ⇒ m=20.

## 7. Kod krok po kroku

Wariant zadania o jajkach: wysokość 1..H, co najwyżej N nieudanych prób.
f(m, e) = liczba wysokości rozróżnialnych m skokami przy e zrzutkach:
f(m, e) = f(m-1, e) + f(m-1, e-1) + 1. Szukamy najmniejszego m z f(m, N) >= H.

### `rozwiazanie`

```python
def rozwiazanie(h, n):
    f = [0] * (n + 1)  # f[e] dla bieżącego m
    m = 0
    while f[n] < h:
        m += 1
        for e in range(n, 0, -1):
            f[e] = f[e] + f[e - 1] + 1
    return m
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(m\cdot N)$ | $O(N)$ |
| Podejście naiwne (rekurencja minimax po wszystkich wysokościach) | $O(H^N)$ | – |

**Dlaczego tak:** Dla rosnącego m aktualizujemy f(m,e) dla e≤N, aż f(m,N)≥H. Pamięć: dwie tablice N.

Zmienna *n*: m≤H – liczba skoków.

Dla n = 250 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 6,2·10⁴ operacji, a podejście naiwne (rekurencja minimax po wszystkich wysokościach) – ≈ 1,1·10¹² (liczone dla n = 40 w wykładniku).

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

N≥2; H≥150.

## Pliki

- [`zad3.py`](zad3.py) – Python
- [`zad3.cpp`](zad3.cpp) – C++17
- [`zad3.ipynb`](zad3.ipynb) – notebook
- [`zad3.pdf`](zad3.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
