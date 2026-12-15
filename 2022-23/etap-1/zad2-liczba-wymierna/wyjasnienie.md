# Zadanie 2: Liczba wymierna
*Etap I, 2022/23*

## Treść

Dla liczb naturalnych $L,M\le10^6$ wypisać „ładne” rozwinięcie dziesiętne ułamka $L/M$: skończone (`0.5`), okresowe z okresem w nawiasie (`0.1(23)`) lub całkowite (`2`).

**Przykład:** `61 495` $\Rightarrow$ `0.1(23)`.

## Pomysł i algorytm

Dzielenie pisemne. Zapamiętujemy, przy której cyfrze po przecinku pojawiła się dana reszta. Reszta $0$ oznacza rozwinięcie skończone; powtórzenie reszty $r$ oznacza, że okres zaczyna się od pozycji, na której $r$ wystąpiła po raz pierwszy.

## Krok po kroku (przejście przez kod)

"Ładne" rozwinięcie dziesiętne L/M: skończone (0.5), okresowe (0.1(23)),
lub całkowite (2). Dzielenie pisemne z zapamiętywaniem reszt.

### `rozwiazanie`

```python
def rozwiazanie(l, m):
    calk, r = divmod(l, m)
    if r == 0:
        return str(calk)
    cyfry = []
    widziane = {}  # reszta -> pozycja pierwszej cyfry, którą z niej uzyskano
    while r and r not in widziane:
        widziane[r] = len(cyfry)
        r *= 10
        cyfry.append(str(r // m))
        r %= m
    if r == 0:
        return f"{calk}." + "".join(cyfry)
    p = widziane[r]
    return f"{calk}." + "".join(cyfry[:p]) + "(" + "".join(cyfry[p:]) + ")"
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Czas i pamięć $O(M)$ (reszt jest mniej niż $M$).

## Przykład

Wejście:
```
61 495
```
Wyjście:
```
0.1(23)
```

## Pliki

- [`zad2.py`](zad2.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad2.cpp`](zad2.cpp) — rozwiązanie w C++17
- [`zad2.ipynb`](zad2.ipynb) — notebook z objaśnieniem krok po kroku
