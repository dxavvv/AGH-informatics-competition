# Zadanie 3: Cyfry pierwiastka
*Etap III, 2018/19*

## 1. Treść

Obliczyć sumę $n$ pierwszych cyfr po przecinku liczby $\sqrt m$, $m\le 10^8$, $n<100$. Przykład: $m=2,n=4\to 11$ (cyfry 4142).

## 2. Przykład

Wejście:
```
2 4
```
Wyjście:
```
11
```

## 3. Intuicja

⌊√(m·10^{2n})⌋ daje n cyfr po przecinku.

## 4. Algorytm

Obliczamy $\lfloor\sqrt{m\cdot 10^{2n}}\rfloor$ liczbami wielocyfrowymi; ostatnie $n$ cyfr wyniku to szukane cyfry. W Pythonie: `math.isqrt`; w C++: pierwiastek „szkolny” cyfra po cyfrze.

## 5. Dlaczego to działa

Metoda szkolna wyznacza dokładne cyfry bez błędu zaokrągleń.

## 6. Przykład krok po kroku

√2: 1,4142… ⇒ n=4: 4+1+4+2=11.

## 7. Kod krok po kroku

Suma n kolejnych cyfr po przecinku liczby sqrt(m): isqrt(m * 10^(2n)) daje
sqrt(m) * 10^n obcięte do całości; jego ostatnie n cyfr to cyfry po przecinku.

### `rozwiazanie`

```python
def rozwiazanie(m, n):
    w = isqrt(m * 10 ** (2 * n))
    cyfry = str(w).zfill(n)[-n:]
    return sum(map(int, cyfry))
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(n^2)$ | $O(n)$ |
| Podejście naiwne (zmiennoprzecinkowe sqrt (za mała precyzja)) | $\text{błędne}$ | – |

**Dlaczego tak:** Pierwiastek całkowity liczby 2n-cyfrowej cyfra po cyfrze: n kroków po O(n). Pamięć O(n).

Zmienna *n*: n < 100 – liczba cyfr.

Dla n = 100 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁴ operacji, a podejście naiwne (zmiennoprzecinkowe sqrt (za mała precyzja)) – 100.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

m idealny kwadrat: cyfry zerowe.

## Pliki

- [`zad3.py`](zad3.py) – Python
- [`zad3.cpp`](zad3.cpp) – C++17
- [`zad3.ipynb`](zad3.ipynb) – notebook
- [`zad3.pdf`](zad3.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
