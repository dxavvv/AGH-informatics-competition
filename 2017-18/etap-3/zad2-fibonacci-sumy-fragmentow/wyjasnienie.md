# Zadanie 2: Fibonacci – sumy fragmentów
*Etap III, 2017/18*

## Treść

Ciąg Fibonacciego: $f_0=f_1=1$. Dla $0<N<10^6$ wypisać najmniejszą liczbę większą od $N$, która nie jest sumą spójnego fragmentu ciągu. Przykład: $17\to 22$ (liczby 9, 14, 15, 17, 22 nie są sumami).

## Pomysł i algorytm

Generujemy sumy wszystkich spójnych fragmentów nieprzekraczające $L=2N+100$ (kilkadziesiąt wyrazów ciągu) i szukamy pierwszej luki $>N$; w razie braku podwajamy $L$.

## Krok po kroku (przejście przez kod)

f0 = f1 = 1. Szukamy najmniejszej liczby > N, która nie jest sumą spójnego
fragmentu ciągu. Generujemy wszystkie takie sumy do limitu L (kilkadziesiąt
wyrazów), a jeśli w (N, L] brak luki, podwajamy L.

### `rozwiazanie`

```python
def rozwiazanie(n):
    limit = 2 * n + 100
    while True:
        fib = [1, 1]
        while fib[-1] <= limit:
            fib.append(fib[-1] + fib[-2])
        sumy = set()
        for i in range(len(fib)):
            s = 0
            for j in range(i, len(fib)):
                s += fib[j]
                if s > limit:
                    break
                sumy.add(s)
        for x in range(n + 1, limit + 1):
            if x not in sumy:
                return x
        limit *= 2
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(\log^2 L + L)$.

## Przykład

Wejście:
```
17
```
Wyjście:
```
22
```

## Pliki

- [`zad2.py`](zad2.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad2.cpp`](zad2.cpp) — rozwiązanie w C++17
- [`zad2.ipynb`](zad2.ipynb) — notebook z objaśnieniem krok po kroku
