# Zadanie 2: Fibonacci – sumy fragmentów
*Etap III, 2017/18*

## 1. Treść

Ciąg Fibonacciego: $f_0=f_1=1$. Dla $0<N<10^6$ wypisać najmniejszą liczbę większą od $N$, która nie jest sumą spójnego fragmentu ciągu. Przykład: $17\to 22$ (liczby 9, 14, 15, 17, 22 nie są sumami).

## 2. Przykład

Wejście:
```
17
```
Wyjście:
```
22
```

## 3. Intuicja

Ciąg rośnie wykładniczo, więc fragmentów jest ≈ log²L.

## 4. Algorytm

Generujemy sumy wszystkich spójnych fragmentów nieprzekraczające $L=2N+100$ (kilkadziesiąt wyrazów ciągu) i szukamy pierwszej luki $>N$; w razie braku podwajamy $L$.

## 5. Dlaczego to działa

Pierwsza liczba >N bez reprezentacji to odpowiedź.

## 6. Przykład krok po kroku

N=17 ⇒ 22 (9,14,15,17 nie są sumami).

## 7. Kod krok po kroku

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

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(\log^2 L+L)$ | $O(L)$ |
| Podejście naiwne (sprawdzenie, czy N jest sumą fragmentu dla każdego N) | $O(N\log^2 N)$ | – |

**Dlaczego tak:** Generujemy sumy fragmentów ≤L i szukamy luki; dodatkowo tablica L.

Zmienna *n*: L≈2N+100.

Dla n = 2.0·10⁶ (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 2,0·10⁶ operacji, a podejście naiwne (sprawdzenie, czy N jest sumą fragmentu dla każdego N) – ≈ 4,0·10¹².

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

N małe (1).

## Pliki

- [`zad2.py`](zad2.py) – Python
- [`zad2.cpp`](zad2.cpp) – C++17
- [`zad2.ipynb`](zad2.ipynb) – notebook
- [`zad2.pdf`](zad2.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
