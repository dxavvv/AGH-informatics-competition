# Zadanie 2: Liczby Armstronga
*Etap III, 2025/26*

## Treść

Liczba Armstronga jest równa sumie swoich cyfr podniesionych do potęgi równej liczbie cyfr. Liczba *zbliżona* do liczby Armstronga to taka, której ta suma $S$ różni się od niej co najwyżej cyfrą jedności, tj.\ $\lfloor S/10\rfloor=\lfloor n/10\rfloor$ (np.\ 13: $S=10$; 46 nie, bo $S=52$). Policzyć takie liczby mniejsze od $N\le10^{10}$.

**Przykład:** $N=50\Rightarrow$ `15`.

## Pomysł i algorytm

Suma $S$ zależy tylko od multizbioru cyfr. Dla każdej długości $k\le10$ przeglądamy wszystkie multizbiory $k$ cyfr (co najwyżej $\binom{19}{9}=92378$), liczymy $S=\sum d^k$ i sprawdzamy 10 liczb z dziesiątki zawierającej $S$: czy mają $k$ cyfr, są $<N$ i spełniają definicję. Wyniki zbieramy w zbiorze (bez powtórzeń). Poprawność potwierdzono porównaniem z brute-force dla małych $N$.

## Krok po kroku (przejście przez kod)

Liczba n jest zbliżona do liczby Armstronga, gdy suma S cyfr podniesionych do
potęgi k (k = liczba cyfr) różni się od n co najwyżej cyfrą jedności, czyli
S // 10 == n // 10 (np. 13: S=10, 46 nie: S=52). Zliczamy takie n < N.
Zamiast przeglądać wszystkie n (do 10^10), dla każdego multizbioru k cyfr
liczymy S = suma d^k; szukane n leży w tej samej dziesiątce co S.

### `f`

```python
def f(n, k):
    return sum(int(c) ** k for c in str(n))
```


### `rozwiazanie`

```python
def rozwiazanie(gran):
    znalezione = set()
    for k in range(1, len(str(gran - 1)) + 1 if gran > 1 else 1):
        for cyfry in combinations_with_replacement(range(10), k):
            s = sum(d ** k for d in cyfry)
            for n in range(s // 10 * 10, s // 10 * 10 + 10):
                if 1 <= n < gran and len(str(n)) == k and f(n, k) // 10 == n // 10:
                    znalezione.add(n)
    return len(znalezione)
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Około $2\cdot10^5$ multizbiorów razem, każdy z 10 kandydatami.

## Przykład

Wejście:
```
50
```
Wyjście:
```
15
```

## Uwagi

Przyjęta definicja: S/10 == n/10 (dzielenie całkowite). Pierwsza próba (|S−n| ≤ ostatnia cyfra) błędnie wliczała 46.

## Pliki

- [`zad2.py`](zad2.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad2.cpp`](zad2.cpp) — rozwiązanie w C++17
- [`zad2.ipynb`](zad2.ipynb) — notebook z objaśnieniem krok po kroku
