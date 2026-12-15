# Zadanie 3: Liczby złożone
*Etap I, 2022/23*

## 1. Treść

Do zbudowania liczby w systemie dwójkowym używamy dokładnie $A$ zer i $B$ jedynek ($1\le A,B\le10$), a najstarszy bit to 1. Policzyć, ile takich liczb jest złożonych.

**Przykład:** `3 2` $\Rightarrow$ `3` (18, 20, 24).

## 2. Przykład

Wejście:
```
3 2
```
Wyjście:
```
3
```

## 3. Intuicja

Liczby mają ≤20 bitów, więc wystarczy jedno sito.

## 4. Algorytm

Liczby mają $A+B\le20$ bitów, więc są mniejsze od $2^{20}$. Sito Eratostenesa do $2^{A+B}$, potem przegląd wszystkich liczb z najstarszym bitem 1 i dokładnie $B$ jedynkami (w Pythonie: kombinacje pozycji pozostałych $B-1$ jedynek). Liczba $>1$ nie będąca pierwszą jest złożona.

## 5. Dlaczego to działa

Liczba >1 niebędąca pierwszą jest złożona; kombinacje zapewniają dokładnie B jedynek i najstarszy bit 1.

## 6. Przykład krok po kroku

A=3,B=2: liczby 18,20,24 są złożone ⇒ wynik 3.

## 7. Kod krok po kroku

Liczby binarne z dokładnie A zerami i B jedynkami, zaczynające się od 1.
Liczymy te, które są złożone. Wszystkie takie liczby to 1 na początku
i dowolne rozmieszczenie pozostałych B-1 jedynek na A+B-1 pozycjach.

### `rozwiazanie`

```python
def rozwiazanie(a, b):
    dl = a + b
    maks = 1 << dl
    sito = bytearray([1]) * maks  # sito[x] = 1 <=> x pierwsza (po przesianiu)
    sito[0] = sito[1] = 0
    for i in range(2, int(maks ** 0.5) + 1):
        if sito[i]:
            sito[i * i::i] = bytearray(len(range(i * i, maks, i)))
    wynik = 0
    for poz in combinations(range(dl - 1), b - 1):
        x = 1 << (dl - 1)
        for p in poz:
            x |= 1 << p
        if x > 1 and not sito[x]:
            wynik += 1
    return wynik
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(2^{A+B}\log\log 2^{A+B})$ | $O(2^{A+B})$ |
| Podejście naiwne (test pierwszości dzieleniem próbnym dla każdej liczby) | $O(2^{A+B}\cdot 2^{(A+B)/2})$ | – |

**Dlaczego tak:** Sito Eratostenesa do 2^(A+B) ≈ 10^6; potem przegląd wszystkich liczb o B jedynkach. Pamięć: tablica sita.

Zmienna *n*: A+B – liczba bitów (≤20).

Dla n = 20 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁶ operacji, a podejście naiwne (test pierwszości dzieleniem próbnym dla każdej liczby) – ≈ 1,1·10⁹ (liczone dla n = 30 w wykładniku).

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Liczby 1 i pierwsze nie liczą się jako złożone.

## Pliki

- [`zad3.py`](zad3.py) – Python
- [`zad3.cpp`](zad3.cpp) – C++17
- [`zad3.ipynb`](zad3.ipynb) – notebook
- [`zad3.pdf`](zad3.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
