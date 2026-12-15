# Zadanie 5: Liczba pierwsza
*Etap I, 2022/23*

## 1. Treść

Znaleźć najmniejszą liczbę pierwszą o sumie cyfr $N$ ($2\le N\le100$) i cyfrach w porządku niemalejącym. Gdy nie istnieje: `BRAK`.

**Przykład:** $N=13\Rightarrow$ `67`.

## 2. Przykład

Wejście:
```
13
```
Wyjście:
```
67
```

## 3. Intuicja

Cyfry w porządku niemalejącym ⇒ liczba jest wyznaczona przez multizbiór cyfr. Szukamy najmniejszej pierwszej.

## 4. Algorytm

- Jeśli $3\mid N$ i $N\ne3$, liczba jest podzielna przez 3, a więc złożona – `BRAK`.
- W przeciwnym razie sprawdzamy kolejne długości (od $\lceil N/9\rceil$), a w obrębie długości niemalejące ciągi cyfr o sumie $N$ w kolejności leksykograficznej (czyli rosnąco liczbowo). Pierwsza znaleziona liczba pierwsza jest odpowiedzią.
- Test pierwszości: deterministyczny Miller–Rabin. Wersja C++ przeszukuje do 18 cyfr (64 bity); wystarcza dla $N\le100$ (min.\ długość to 12).

## 5. Dlaczego to działa

Dla ustalonej długości kolejność leksykograficzna niemalejących ciągów to kolejność rosnąca; mniejsza długość oznacza mniejszą liczbę.

## 6. Przykład krok po kroku

N=13: 67 (6+7=13, cyfry rosnące, liczba pierwsza).

## 7. Kod krok po kroku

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

### `generuj` – Niemalejące ciągi cyfr o długości dl i sumie suma, rosnąco.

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

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(\text{liczba kandydatów}\cdot\log^2 n)$ | $O(1)$ |
| Podejście naiwne (sprawdzanie kolejnych liczb pierwszych i ich sumy cyfr) | $O(10^{12})$ | – |

**Dlaczego tak:** Liczba niemalejących ciągów cyfr o sumie N jest niewielka, a pierwsza liczba pierwsza trafia się szybko (gęstość 1/ln). Pamięć stała.

Zmienna *n*: liczba przeglądanych kandydatów (mała).

Dla n = 10⁴ (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁴ operacji, a podejście naiwne (sprawdzanie kolejnych liczb pierwszych i ich sumy cyfr) – ≈ 1,0·10⁴.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

N podzielne przez 3 i N≠3 ⇒ liczba złożona ⇒ BRAK.

## 10. Uwagi

Wersja C++ przeszukuje liczby do 18 cyfr.

## Pliki

- [`zad5.py`](zad5.py) – Python
- [`zad5.cpp`](zad5.cpp) – C++17
- [`zad5.ipynb`](zad5.ipynb) – notebook
- [`zad5.pdf`](zad5.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
