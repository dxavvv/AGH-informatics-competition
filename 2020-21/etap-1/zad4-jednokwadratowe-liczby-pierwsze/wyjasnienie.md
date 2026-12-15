# Zadanie 4: Jednokwadratowe liczby pierwsze
*Etap I, 2020/21*

## 1. Treść

Liczbę nazywamy jednokwadratową, gdy iteracja sumy kwadratów cyfr kończy się wynikiem 1. Znaleźć $K$-tą liczbę w przedziale $[L,U]$ ($U\le10^9$), która jest jednocześnie pierwsza i jednokwadratowa, lub $-1$.

**Przykłady:** `1 30 3` $\Rightarrow$ `19`; `12 33 5` $\Rightarrow$ `-1`.

## 2. Przykład

Wejście:
```
12 33 5
```
Wyjście:
```
-1
```

## 3. Intuicja

Sito segmentowe wyznacza pierwsze w przedziale, a „szczęśliwość” liczby sprawdzamy tablicą dla sum kwadratów cyfr (wartości ≤730).

## 4. Algorytm

Sito segmentowe: pierwsze do $\sqrt U$, potem przesiewamy kolejne segmenty $[L,U]$. Dla każdej liczby pierwszej liczymy sumę kwadratów cyfr (tablica sum dla bloków trzycyfrowych); wartość nie przekracza 730, więc jej szczęśliwość mamy w małej tablicy. Zliczamy do $K$-tej.

## 5. Dlaczego to działa

Liczba jest jednokwadratowa, gdy iteracja sumy kwadratów cyfr kończy się 1; tablica dla 1..730 rozstrzyga o tym w O(1).

## 6. Przykład krok po kroku

Szczęśliwe pierwsze: 7, 13, 19, 23, 31,… (dla L=1).

## 7. Kod krok po kroku

K-ta liczba z [L,U], która jest pierwsza i "jednokwadratowa" (szczęśliwa:
iteracja sumy kwadratów cyfr dochodzi do 1). Sito segmentowe + tablica
sum kwadratów cyfr dla 3-cyfrowych bloków. Dla dużych zakresów wolne
(czysty Python) – wersja C++ jest szybka.

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O((U-L)\log\log U+\sqrt U)$ | $O(\sqrt U+(\text{segment}))$ |
| Podejście naiwne (dzielenie próbne każdej liczby w [L,U]) | $O((U-L)\sqrt U)$ | – |

**Dlaczego tak:** Sito segmentowe działa w O(n log log n) na liczbach przedziału, pamięć tylko jeden segment plus pierwsze do √U.

Zmienna *n*: U−L – szerokość przedziału (do 10^9).

Dla n = 10⁹ (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 3,0·10¹⁰ operacji, a podejście naiwne (dzielenie próbne każdej liczby w [L,U]) – ≈ 1,0·10¹⁸.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

K-ta może nie istnieć ⇒ −1; pierwsze 1 nie jest pierwsze.

## 10. Uwagi

Czysty Python jest wolny dla pełnego zakresu 10^9; wersja C++ jest przeznaczona do dużych danych.

## Pliki

- [`zad4.py`](zad4.py) – Python
- [`zad4.cpp`](zad4.cpp) – C++17
- [`zad4.ipynb`](zad4.ipynb) – notebook
- [`zad4.pdf`](zad4.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
