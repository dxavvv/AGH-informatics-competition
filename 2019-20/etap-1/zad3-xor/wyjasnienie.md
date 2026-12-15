# Zadanie 3: XOR
*Etap I, 2019/20*

## Treść

Tablica $x$ powstała jako $x[i]=a_0\oplus\dots\oplus a_{i-1}\oplus a_{i+1}\oplus\dots\oplus a_{N-1}$ dla liczb $a_i\in[0,2^{30})$; niektóre $x[i]$ to $-1$ (nieznane). Znaleźć najmniejszą możliwą sumę $a_i$ lub $-1$.

**Przykłady:** `1 -1 3` $\Rightarrow$ `3`; `0 0 1` $\Rightarrow$ `-1`.

## Pomysł i algorytm

Niech $S=\bigoplus a_i$; wtedy $x[i]=S\oplus a_i$, czyli $a_i=S\oplus x[i]$ dla znanych $x[i]$. Bity są niezależne. Dla każdego bitu próbujemy $S_b\in\{0,1\}$: znane $a_i$ mają bity $S_b\oplus x_{i,b}$; niech $t$ będzie ich parzystością. Jeśli są nieznane elementy, dokładamy jedną jedynkę, gdy $S_b\ne t$ (koszt $=$ jedynki $+(S_b\oplus t)$); jeśli nie ma nieznanych, wymagamy $t=S_b$. Bierzemy tańszą opcję, suma $=\sum_b 2^b\cdot\text{koszt}_b$; brak opcji dla bitu $\Rightarrow-1$.

## Krok po kroku (przejście przez kod)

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


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(30N)$.

## Przykład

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

## Pliki

- [`zad3.py`](zad3.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad3.cpp`](zad3.cpp) — rozwiązanie w C++17
- [`zad3.ipynb`](zad3.ipynb) — notebook z objaśnieniem krok po kroku
