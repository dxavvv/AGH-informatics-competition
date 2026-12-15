# Zadanie 6: Ciąg
*Etap I, 2022/23*

## 1. Treść

Dany jest ciąg $N$ dodatnich ułamków $L_i/M_i$ ($3\le N\le1000$, $L_i,M_i\le1000$). Wyznaczyć długość najdłuższego spójnego fragmentu (co najmniej 3 elementy) będącego ciągiem geometrycznym, albo `BRAK`.

**Przykład:** `1/10, 1/8, 1/4, 1/2, 3/4, 9/8, 27/16, 1/2` $\Rightarrow$ `4`.

## 2. Przykład

Wejście:
```
8
1 10 1 8 1 4 1 2 3 4 9 8 27 16 5 10
```
Wyjście:
```
4
```

## 3. Intuicja

Fragment długości k jest geometryczny, gdy ma k−1 równych kolejnych ilorazów.

## 4. Algorytm

Liczymy ilorazy $q_i=a_{i+1}/a_i$ (dokładnie, jako ułamki lub mnożeniem na krzyż). Fragment długości $k$ ma $k-1$ równych kolejnych ilorazów. Szukamy najdłuższej serii równych ilorazów; jeśli ma co najmniej 2, odpowiedzią jest jej długość $+1$.

## 5. Dlaczego to działa

Najdłuższa seria równych ilorazów q_i daje najdłuższy fragment (długość serii +1).

## 6. Przykład krok po kroku

1/2,3/4,9/8,27/16: wszystkie ilorazy 3/2 ⇒ długość 4.

## 7. Kod krok po kroku

Najdłuższy spójny fragment (>= 3 elementy) będący ciągiem geometrycznym
liczb wymiernych. Porównujemy kolejne ilorazy a[i+1]/a[i] (jako ułamki).

### `rozwiazanie`

```python
def rozwiazanie(a):
    n = len(a)
    ilorazy = [a[i + 1] / a[i] for i in range(n - 1)]
    najlepszy = 0
    seria = 1  # liczba kolejnych równych ilorazów
    for i in range(1, len(ilorazy)):
        seria = seria + 1 if ilorazy[i] == ilorazy[i - 1] else 1
        najlepszy = max(najlepszy, seria)
    return najlepszy + 1 if najlepszy >= 2 else None  # fragment: seria + 1 elementów
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N)$ | $O(1)$ |
| Podejście naiwne (sprawdzanie wszystkich fragmentów) | $O(N^3)$ | – |

**Dlaczego tak:** Jedno przejście po ilorazach, porównywanych dokładnie przez mnożenie na krzyż. Pamięć stała (tablica ilorazów O(N) lub wcale).

Zmienna *n*: N – długość ciągu.

Dla n = 1000 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10³ operacji, a podejście naiwne (sprawdzanie wszystkich fragmentów) – ≈ 1,0·10⁹.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Seria <2 ilorazów ⇒ BRAK (fragment <3 elementów).

## Pliki

- [`zad6.py`](zad6.py) – Python
- [`zad6.cpp`](zad6.cpp) – C++17
- [`zad6.ipynb`](zad6.ipynb) – notebook
- [`zad6.pdf`](zad6.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
