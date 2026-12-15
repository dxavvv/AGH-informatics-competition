# Zadanie 2: Lamps
*Etap I, 2026/27*

## Treść

Aleja ma $N$ latarni ($3\le N\le100$), każda z 256 diod LED o mocy 1 W.
Dane jest, ile diod w każdej latarni jest uszkodzonych ($\le 50$).
Można wyłączyć latarnie, ale nie więcej niż dwie kolejne. Należy obliczyć
maksymalne ograniczenie poboru mocy.

**Przykład:** dla `10` i `28 20 30 20 29 28 21 30 20 18`
wynikiem jest `1637`.

## Pomysł i algorytm

Programowanie dynamiczne. Moc $i$-tej latarni to $m_i=256-u_i$ ($u_i$ –
liczba uszkodzonych diod). Stan: $dp[j]$ – maksymalna oszczędność, gdy
ostatnie $j\in\{0,1,2\}$ latarni jest wyłączonych. Przejścia dla kolejnej latarni:
\begin{align*}
dp'[0] &= \max(dp[0],dp[1],dp[2]) &&\text{(latarnia włączona)}

dp'[1] &= dp[0]+m_i &&\text{(wyłączona po włączonej)}

dp'[2] &= dp[1]+m_i &&\text{(druga wyłączona z rzędu)}
\end{align*}
Początek: $dp=(0,-\infty,-\infty)$. Wynik: $\max_j dp[j]$.

## Krok po kroku (przejście przez kod)

Wyłączamy część latarni (nie więcej niż dwie kolejne), maksymalizując
oszczędność mocy. Moc latarni = 256 - liczba uszkodzonych diod.

### `rozwiazanie`

```python
def rozwiazanie(uszkodzone):
    # dp[j] = maks. oszczędność, gdy na końcu jest j kolejnych wyłączonych lamp.
    dp = [0, MINUS_NIESKONCZONOSC, MINUS_NIESKONCZONOSC]
    for u in uszkodzone:
        moc = 256 - u
        dp = [
            max(dp),            # lampa włączona -> seria wyłączonych się zeruje
            dp[0] + moc,        # wyłączona, poprzednia włączona
            dp[1] + moc,        # wyłączona, poprzednia też wyłączona
        ]
    return max(dp)
```

1. dp[j] = maks. oszczędność, gdy na końcu jest j kolejnych wyłączonych lamp.

**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Czas $O(N)$, pamięć $O(1)$.

## Przykład

Wejście:
```
10
28 20 30 20 29 28 21 30 20 18
```
Wyjście:
```
1637
```

## Pliki

- [`zad2.py`](zad2.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad2.cpp`](zad2.cpp) — rozwiązanie w C++17
- [`zad2.ipynb`](zad2.ipynb) — notebook z objaśnieniem krok po kroku
