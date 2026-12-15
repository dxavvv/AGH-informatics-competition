# Zadanie 2: Liczba wymierna
*Etap I, 2022/23*

## 1. Treść

Dla liczb naturalnych $L,M\le10^6$ wypisać „ładne” rozwinięcie dziesiętne ułamka $L/M$: skończone (`0.5`), okresowe z okresem w nawiasie (`0.1(23)`) lub całkowite (`2`).

**Przykład:** `61 495` $\Rightarrow$ `0.1(23)`.

## 2. Przykład

Wejście:
```
61 495
```
Wyjście:
```
0.1(23)
```

## 3. Intuicja

Dzielenie pisemne: gdy reszta się powtarza, cyfry zaczynają się powtarzać – to okres.

## 4. Algorytm

Dzielenie pisemne. Zapamiętujemy, przy której cyfrze po przecinku pojawiła się dana reszta. Reszta $0$ oznacza rozwinięcie skończone; powtórzenie reszty $r$ oznacza, że okres zaczyna się od pozycji, na której $r$ wystąpiła po raz pierwszy.

## 5. Dlaczego to działa

Reszta jednoznacznie wyznacza dalszą część rozwinięcia, więc pierwsze powtórzenie reszty wyznacza początek okresu.

## 6. Przykład krok po kroku

61/495: 0.1(23) – reszta po cyfrze 1 powtarza się po dwóch kolejnych cyfrach 2 i 3.

## 7. Kod krok po kroku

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

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(M)$ | $O(M)$ |
| Podejście naiwne (dzielenie z dopisywaniem cyfr bez wykrywania okresu (nieskończona pętla)) | $\infty$ | – |

**Dlaczego tak:** Różnych reszt jest mniej niż M, więc po ≤M krokach reszta się powtórzy lub zeruje. Pamięć: słownik reszt O(M).

Zmienna *n*: M – mianownik.

Dla n = 10⁶ (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁶ operacji, a podejście naiwne (dzielenie z dopisywaniem cyfr bez wykrywania okresu (nieskończona pętla)) – ≈ 1,0·10⁶.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Ułamek całkowity (4/2=2); rozwinięcie skończone (0.5); całość >1.

## Pliki

- [`zad2.py`](zad2.py) – Python
- [`zad2.cpp`](zad2.cpp) – C++17
- [`zad2.ipynb`](zad2.ipynb) – notebook
- [`zad2.pdf`](zad2.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
