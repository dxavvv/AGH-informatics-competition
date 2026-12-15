# Zadanie 5: Równanie A+B+C+D=E
*Etap I, 2020/21*

## 1. Treść

Niech $p$ to ciąg liczb pierwszych, $q[i]=p[i]\,p[i+D]$ dla $i<N$ ($N,D\le2500$). Policzyć rozwiązania $A+B+C+D=E$ takie, że $A\le B\le C\le D$ i wszystkie liczby należą do $\{q[0],\dots,q[N-1]\}$.

**Przykłady:** `15 1` $\Rightarrow$ `2`; `2470 0` $\Rightarrow$ `0`.

## 2. Przykład

Wejście:
```
15 1
```
Wyjście:
```
2
```

## 3. Intuicja

Tylko q[0] jest parzyste. Ponieważ E jest nieparzyste, wśród A..D liczba wyrazów równych q[0] jest nieparzysta (1 lub 3).

## 4. Algorytm

- Parzystość: tylko $q[0]$ jest parzyste. Ponieważ $E\ge4q[0]>q[0]$, $E$ jest nieparzyste, więc wśród $A,B,C,D$ liczba wyrazów równych $q[0]$ jest nieparzysta: 1 albo 3.
- 3 wyrazy: $3q[0]+q[d]\in Q$ – sprawdzenie w zbiorze, $O(N)$.
- 1 wyraz: $A=q[0]$, szukamy $b\le c\le d$, $e$ z $q[b]+q[c]+q[d]=q[e]-q[0]$. Łączymy w środku po $c$: iterując $c$ malejąco wstawiamy do słownika sumy $Y=q[e]-q[0]-q[d]$ dla $d\ge c$ (tylko $Y\le2q[c]$) i dla każdego $b\le c$ dodajemy liczbę wystąpień $q[b]+q[c]$.

## 5. Dlaczego to działa

Dla jednego q[0] łączymy w środku po c, wstawiając do słownika sumy Y=q[e]−q[0]−q[d]; dla każdego b≤c zliczamy dopasowania.

## 6. Przykład krok po kroku

Ręczny ślad byłby bardzo długi; poprawność sprawdzono brute-forcem na małych N (patrz przykład z treści w notebooku).

## 7. Kod krok po kroku

q[i] = p[i] * p[i+D]. Tylko q[0] jest parzyste (pozostałe nieparzyste), a
E musi być nieparzyste (suma 4 liczb = E >= 4*q[0] > q[0]). Zatem wśród
A..D liczba wyrazów q[0] jest nieparzysta (1 lub 3):
  * trzy razy q[0] i jedno q[d]: sprawdzamy 3*q0 + q[d] in Q,
  * A = q0 oraz nieparzyste B<=C<=D: q[b]+q[c]+q[d] = q[e]-q0.
Drugi przypadek: łączenie "w środku" po c (b<=c<=d) ze słownikiem
sum Y(d,e) = q[e]-q0-q[d].

### `pierwsze`

```python
def pierwsze(ile):
    gran = 100000
    sito = bytearray([1]) * (gran + 1)
    sito[0:2] = b"\x00\x00"
    for i in range(2, int(gran ** 0.5) + 1):
        if sito[i]:
            sito[i * i::i] = bytearray(len(range(i * i, gran + 1, i)))
    p = [i for i in range(gran + 1) if sito[i]]
    assert len(p) >= ile
    return p[:ile]
```

### `rozwiazanie`

```python
def rozwiazanie(n, d):
    p = pierwsze(n + d)
    q = [p[i] * p[i + d] for i in range(n)]
    zbior = set(q)
    q0 = q[0]
    wynik = sum(1 for x in q if 3 * q0 + x in zbior)
    y = {}
    for c in range(n - 1, 0, -1):
        # dodaj sumy Y dla d = c: q[e]-q0-q[c], tylko takie, które mogą się
        # zgadzać z q[b]+q[c] <= 2*q[c]
        gorna = 3 * q[c] + q0
        for e in range(bisect_right(q, q0 + q[c]), bisect_right(q, gorna)):
            v = q[e] - q0 - q[c]
            y[v] = y.get(v, 0) + 1
        for b in range(1, c + 1):
            s = q[b] + q[c]
            if s in y:
                wynik += y[s]
    return wynik
```

1. dodaj sumy Y dla d = c: q[e]-q0-q[c], tylko takie, które mogą się
2. zgadzać z q[b]+q[c] <= 2*q[c]

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N^2)$ | $O(N^2)$ |
| Podejście naiwne (wszystkie czwórki (A,B,C,D): O(N⁴)) | $O(N^4)$ | – |

**Dlaczego tak:** Trik z parzystością redukuje do O(N) (3 wyrazy q₀) lub O(N²) (meet-in-the-middle z słownikiem sum). Pamięć: słownik sum O(N²).

Zmienna *n*: N – liczba wyrazów q.

Dla n = 2500 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 6,2·10⁶ operacji, a podejście naiwne (wszystkie czwórki (A,B,C,D): O(N⁴)) – ≈ 3,9·10¹³.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

D=0; powtarzające się wyrazy; warunek A≤B≤C≤D.

## 10. Uwagi

Trik z parzystością: tylko q[0] jest parzyste, więc liczba składników q[0] wśród A..D wynosi 1 lub 3; dalej meet-in-the-middle.

## Pliki

- [`zad5.py`](zad5.py) – Python
- [`zad5.cpp`](zad5.cpp) – C++17
- [`zad5.ipynb`](zad5.ipynb) – notebook
- [`zad5.pdf`](zad5.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
