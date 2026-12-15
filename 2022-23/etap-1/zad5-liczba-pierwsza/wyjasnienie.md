# Zadanie 5: Liczba pierwsza
*Etap I, 2022/23*

## Treść

Znaleźć najmniejszą liczbę pierwszą o sumie cyfr $N$ ($2\le N\le100$) i cyfrach w porządku niemalejącym. Gdy nie istnieje: `BRAK`.

**Przykład:** $N=13\Rightarrow$ `67`.

## Pomysł i algorytm

- Jeśli $3\mid N$ i $N\ne3$, liczba jest podzielna przez 3, a więc złożona – `BRAK`.
- W przeciwnym razie sprawdzamy kolejne długości (od $\lceil N/9\rceil$), a w obrębie długości niemalejące ciągi cyfr o sumie $N$ w kolejności leksykograficznej (czyli rosnąco liczbowo). Pierwsza znaleziona liczba pierwsza jest odpowiedzią.
- Test pierwszości: deterministyczny Miller–Rabin. Wersja C++ przeszukuje do 18 cyfr (64 bity); wystarcza dla $N\le100$ (min.\ długość to 12).

## Krok po kroku (przejście przez kod)

Najmniejsza liczba pierwsza o sumie cyfr N i cyfrach niemalejących.
Dla N podzielnego przez 3 (N != 3) liczba byłaby podzielna przez 3 -> BRAK.
Przeglądamy rosnące długości, a w obrębie długości ciągi cyfr w
kolejności leksykograficznej (= rosnąco liczbowo).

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


### `generuj` — Niemalejące ciągi cyfr o długości dl i sumie suma, rosnąco.

```python
def generuj(dl, suma, min_c):
    """Niemalejące ciągi cyfr o długości dl i sumie suma, rosnąco."""
    if dl == 0:
        if suma == 0:
            yield ""
        return
    for c in range(min_c, 10):
        if c * dl > suma:
            break
        if suma - c > 9 * (dl - 1):
            continue
        for reszta in generuj(dl - 1, suma - c, c):
            yield str(c) + reszta
```


### `rozwiazanie`

```python
def rozwiazanie(n):
    if n % 3 == 0 and n != 3:
        return None
    for dl in range(-(-n // 9), MAKS_DLUGOSC + 1):
        for s in generuj(dl, n, 1):
            if pierwsza(int(s)):
                return s
    return None
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Liczba kandydatów dla danej długości jest niewielka (ciągi niemalejące), a pierwszą znajdujemy szybko (gęstość liczb pierwszych $\approx1/\ln x$).

## Przykład

Wejście:
```
13
```
Wyjście:
```
67
```

## Uwagi

Wersja C++ przeszukuje liczby do 18 cyfr.

## Pliki

- [`zad5.py`](zad5.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad5.cpp`](zad5.cpp) — rozwiązanie w C++17
- [`zad5.ipynb`](zad5.ipynb) — notebook z objaśnieniem krok po kroku
