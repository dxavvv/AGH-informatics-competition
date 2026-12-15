# Zadanie 5: The OR Game
*Etap III, 2020/21*

## 1. Treść

Dane są różne liczby $T_1,\dots,T_N$ ($N\le 20$) i liczba $G\le 10^9$. Jaka jest najmniejsza liczba elementów, które trzeba usunąć, by $G$ nie dało się uzyskać jako alternatywa (OR) niepustego podzbioru? Przykład: $G=7$, $T=\{1,2,4,7,8\}\to 2$.

## 2. Przykład

Wejście:
```
5 7
1 2 4 7 8
```
Wyjście:
```
2
```

## 3. Intuicja

Do OR dającego G mogą wejść tylko podmaski G; wyeliminować jeden bit ⇒ G niemożliwe.

## 4. Algorytm

Do alternatywy dających $G$ mogą wejść tylko elementy będące podmaskami $G$. Aby $G$ było nieosiągalne, wystarczy (i trzeba) wyeliminować pewien bit $G$: usuwamy wszystkie użyteczne elementy zawierające ten bit. Wynik to minimum po bitach $G$ z liczby takich elementów.

## 5. Dlaczego to działa

Najtańszy sposób to usunąć wszystkie użyteczne elementy zawierające jeden wybrany bit; wynik to minimum po bitach.

## 6. Przykład krok po kroku

G=7, T={1,2,4,7,8}: użyteczne {1,2,4,7}; bit 0: {1,7}=2, bit1: {2,7}=2, bit2: {4,7}=2 ⇒ 2.

## 7. Kod krok po kroku

G jest osiągalne wtedy i tylko wtedy, gdy alternatywa wszystkich elementów
będących podmaskami G (t & ~G == 0) daje G. Żeby to zepsuć, wystarczy usunąć
wszystkie takie elementy zawierające jakiś bit G; wybieramy bit minimalizujący
liczbę usuwanych elementów (0, jeśli któryś bit nie jest pokryty).

### `rozwiazanie`

```python
def rozwiazanie(g, t):
    uzyteczne = [x for x in t if x & ~g == 0]
    bity = [b for b in range(g.bit_length()) if g >> b & 1]
    return min(sum(1 for x in uzyteczne if x >> b & 1) for b in bity)
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N\log G)$ | $O(N)$ |
| Podejście naiwne (wszystkie podzbiory usuwanych elementów) | $O(2^N)$ | – |

**Dlaczego tak:** Dla każdego bitu G zliczamy użyteczne elementy z tym bitem. Pamięć O(N).

Zmienna *n*: N ≤ 20.

Dla n = 20 (maksymalny rozmiar danych) rozwiązanie wykonuje 20 operacji, a podejście naiwne (wszystkie podzbiory usuwanych elementów) – ≈ 1,0·10⁶.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Bit bez pokrycia ⇒ 0.

## Pliki

- [`zad5.py`](zad5.py) – Python
- [`zad5.cpp`](zad5.cpp) – C++17
- [`zad5.ipynb`](zad5.ipynb) – notebook
- [`zad5.pdf`](zad5.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
