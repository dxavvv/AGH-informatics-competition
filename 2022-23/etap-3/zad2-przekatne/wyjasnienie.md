# Zadanie 2: Przekątne
*Etap III, 2022/23*

## 1. Treść

Ciąg: $A_1=A_2=1$, $A_n=(A_{n-2}\bmod10)+A_{n-1}$. Tablicę $N\times N$ ($N\le40$) wypełniamy kolejnymi wyrazami po spirali zgodnej z ruchem wskazówek zegara od lewego górnego rogu, począwszy od wyrazu $P\le10$. Wypisać sumę elementów leżących na obu przekątnych.

**Przykład:** $N=3$, $P=7\Rightarrow$ `159`.

## 2. Przykład

Wejście:
```
3
7
```
Wyjście:
```
159
```

## 3. Intuicja

Spirala z czterema granicami; ciąg liczony wzorem rekurencyjnym.

## 4. Algorytm

Generujemy $N^2$ wyrazów od numeru $P$ i wpisujemy je po spirali, utrzymując cztery granice (góra, dół, lewo, prawo). Sumujemy $t[i][i]+t[i][N-1-i]$; dla nieparzystego $N$ środek liczy się raz (odejmujemy go raz).

## 5. Dlaczego to działa

Każde pole spirali wypełniane dokładnie raz; środek dla nieparzystego N liczony raz.

## 6. Przykład krok po kroku

N=3, P=7 ⇒ tablica 13 21 24 / 47 50 25 / 43 34 29, suma przekątnych 159.

## 7. Kod krok po kroku

Ciąg: A1 = A2 = 1, A_n = (A_{n-2} mod 10) + A_{n-1}. Wypełniamy tablicę NxN
spiralą zgodną z ruchem wskazówek zegara od lewego górnego rogu, zaczynając
od wyrazu o numerze P. Wynik: suma pól leżących na przekątnych (środek raz).

### `rozwiazanie`

```python
def rozwiazanie(n, p):
    a = [0, 1, 1]
    while len(a) < p + n * n:
        a.append(a[-2] % 10 + a[-1])
    wyrazy = iter(a[p:p + n * n])
    t = [[0] * n for _ in range(n)]
    gora, dol, lewo, prawo = 0, n - 1, 0, n - 1
    while gora <= dol and lewo <= prawo:
        for c in range(lewo, prawo + 1):
            t[gora][c] = next(wyrazy)
        gora += 1
        for r in range(gora, dol + 1):
            t[r][prawo] = next(wyrazy)
        prawo -= 1
        if gora <= dol:
            for c in range(prawo, lewo - 1, -1):
                t[dol][c] = next(wyrazy)
            dol -= 1
        if lewo <= prawo:
            for r in range(dol, gora - 1, -1):
                t[r][lewo] = next(wyrazy)
            lewo += 1
    return sum(t[i][i] + t[i][n - 1 - i] for i in range(n)) - (t[n // 2][n // 2] if n % 2 else 0)
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N^2)$ | $O(N^2)$ |
| Podejście naiwne (ten sam algorytm (trzeba wypełnić N² pól)) | $O(N^2)$ | – |

**Dlaczego tak:** Generujemy N² wyrazów i wpisujemy po spirali. Pamięć: tablica N×N.

Zmienna *n*: N – bok tablicy.

Dla n = 40 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,6·10³ operacji, a podejście naiwne (ten sam algorytm (trzeba wypełnić N² pól)) – ≈ 1,6·10³.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

N nieparzyste (środek).

## Pliki

- [`zad2.py`](zad2.py) – Python
- [`zad2.cpp`](zad2.cpp) – C++17
- [`zad2.ipynb`](zad2.ipynb) – notebook
- [`zad2.pdf`](zad2.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
