# Zadanie 2: Super palindromy pierwsze
*Etap III, 2018/19*

## Treść

Liczba jest super palindromem pierwszym, jeśli jest palindromem pierwszym i po odrzuceniu skrajnych cyfr (wielokrotnie) zawsze pozostaje palindrom pierwszy. Policzyć takie liczby mniejsze od $n<10^{10}$. Przykład: $200\to 7$.

## Pomysł i algorytm

Konstruujemy je od środka: rdzenie $2,3,5,7$ (długość 1) i $11$ (długość 2), potem dokładamy cyfrę $d\in\{1..9\}$ po obu stronach: $y=d\cdot 10^{L+1}+10x+d$, zostawiając tylko liczby pierwsze (test Millera–Rabina). Liczb jest bardzo mało, więc drzewo poszukiwań jest małe.

## Krok po kroku (przejście przez kod)

Liczba jest super palindromem pierwszym, gdy po odrzucaniu par skrajnych cyfr
zawsze pozostaje palindromem pierwszym. Budujemy je od środka: rdzenie 2,3,5,7
(nieparzysta długość) i 11 (parzysta), potem obustronnie dokładamy cyfrę d
(1..9): d*10^(L+1) + 10*x + d, zostawiając tylko liczby pierwsze.

### `pierwsza`

```python
def pierwsza(n):
    if n < 2:
        return False
    for p in BAZY:
        if n % p == 0:
            return n == p
    d, s = n - 1, 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for a in BAZY:
        x = pow(a, d, n)
        if x in (1, n - 1):
            continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True
```


### `rozwiazanie`

```python
def rozwiazanie(gran):
    wszystkie = []
    warstwa = [(x, 1) for x in (2, 3, 5, 7)] + [(11, 2)]
    while warstwa:
        nowa = []
        for x, l in warstwa:
            if x < gran:
                wszystkie.append(x)
            for d in range(1, 10):
                y = d * 10 ** (l + 1) + 10 * x + d
                if y < gran and pierwsza(y):
                    nowa.append((y, l + 2))
        warstwa = nowa
    return len(wszystkie)
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Liczba odwiedzonych węzłów jest niewielka; każdy kosztuje $O(\log^2 y)$.

## Przykład

Wejście:
```
200
```
Wyjście:
```
7
```

## Pliki

- [`zad2.py`](zad2.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad2.cpp`](zad2.cpp) — rozwiązanie w C++17
- [`zad2.ipynb`](zad2.ipynb) — notebook z objaśnieniem krok po kroku
