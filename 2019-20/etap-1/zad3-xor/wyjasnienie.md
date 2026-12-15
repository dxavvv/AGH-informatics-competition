# Zadanie 3: XOR
*Etap I, 2019/20*

## 1. Treść

Tablica $x$ powstała jako $x[i]=a_0\oplus\dots\oplus a_{i-1}\oplus a_{i+1}\oplus\dots\oplus a_{N-1}$ dla liczb $a_i\in[0,2^{30})$; niektóre $x[i]$ to $-1$ (nieznane). Znaleźć najmniejszą możliwą sumę $a_i$ lub $-1$.

**Przykłady:** `1 -1 3` $\Rightarrow$ `3`; `0 0 1` $\Rightarrow$ `-1`.

## 2. Przykład

Wejście:
```
3
0
0
1
```
Wyjście:
```
-1
```

## 3. Intuicja

x[i]=S⊕a_i, gdzie S=XOR wszystkich. Bity są niezależne.

## 4. Algorytm

Niech $S=\bigoplus a_i$; wtedy $x[i]=S\oplus a_i$, czyli $a_i=S\oplus x[i]$ dla znanych $x[i]$. Bity są niezależne. Dla każdego bitu próbujemy $S_b\in\{0,1\}$: znane $a_i$ mają bity $S_b\oplus x_{i,b}$; niech $t$ będzie ich parzystością. Jeśli są nieznane elementy, dokładamy jedną jedynkę, gdy $S_b\ne t$ (koszt $=$ jedynki $+(S_b\oplus t)$); jeśli nie ma nieznanych, wymagamy $t=S_b$. Bierzemy tańszą opcję, suma $=\sum_b 2^b\cdot\text{koszt}_b$; brak opcji dla bitu $\Rightarrow-1$.

## 5. Dlaczego to działa

Dla każdego bitu i hipotezy S_b wyznaczamy parzystość znanych a_i i ewentualnie dokładamy jedną jedynkę dla nieznanych; bierzemy tańszą hipotezę.

## 6. Przykład krok po kroku

Dla jednego bitu: znane a_i mają jedynki o parzystości t. Jeśli S_b≠t i są nieznane elementy, dokładamy jedną jedynkę (koszt +1).

## 7. Kod krok po kroku

x[i] = S xor a[i], gdzie S = xor wszystkich a. Bity są niezależne:
dla każdego bitu wybieramy bit S (0/1) minimalizujący liczbę jedynek.
Znane a[i] = S xor x[i]; nieznane (x[i] = -1) dobieramy tak, by xor
wszystkich bitów = bit S (co najwyżej jedna dodatkowa jedynka).

### `rozwiazanie`

```python
def rozwiazanie(x):
    n = len(x)
    znane = [v for v in x if v != -1]
    nieznane = n - len(znane)
    suma = 0
    for b in range(30):
        najlepsza = None
        for s in (0, 1):
            jedynki = sum(((v >> b) & 1) ^ s for v in znane)
            t = jedynki % 2
            if nieznane:
                koszt = jedynki + (s ^ t)  # dodatkowa jedynka w nieznanym
            elif t == s:
                koszt = jedynki
            else:
                continue  # niemożliwe
            if najlepsza is None or koszt < najlepsza:
                najlepsza = koszt
        if najlepsza is None:
            return -1
        suma += najlepsza << b
    return suma
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N\cdot 30)$ | $O(N)$ |
| Podejście naiwne (próbowanie wszystkich S dla każdego bitu i wszystkich wartości nieznanych) | $O(2^{N})$ | – |

**Dlaczego tak:** Dla każdego z 30 bitów dwie hipotezy S_b i jedno przejście po tablicy. Pamięć O(N).

Zmienna *n*: N – liczba elementów x.

Dla n = 10⁵ (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁵ operacji, a podejście naiwne (próbowanie wszystkich S dla każdego bitu i wszystkich wartości nieznanych) – ≈ 10,0·10³⁰¹⁰².

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Brak nieznanych: wymagamy t=S_b; brak opcji dla bitu ⇒ −1.

## Pliki

- [`zad3.py`](zad3.py) – Python
- [`zad3.cpp`](zad3.cpp) – C++17
- [`zad3.ipynb`](zad3.ipynb) – notebook
- [`zad3.pdf`](zad3.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
