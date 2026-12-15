# Zadanie 4: Jednokwadratowe liczby pierwsze
*Etap I, 2020/21*

## Treść

Liczbę nazywamy jednokwadratową, gdy iteracja sumy kwadratów cyfr kończy się wynikiem 1. Znaleźć $K$-tą liczbę w przedziale $[L,U]$ ($U\le10^9$), która jest jednocześnie pierwsza i jednokwadratowa, lub $-1$.

**Przykłady:** `1 30 3` $\Rightarrow$ `19`; `12 33 5` $\Rightarrow$ `-1`.

## Pomysł i algorytm

Sito segmentowe: pierwsze do $\sqrt U$, potem przesiewamy kolejne segmenty $[L,U]$. Dla każdej liczby pierwszej liczymy sumę kwadratów cyfr (tablica sum dla bloków trzycyfrowych); wartość nie przekracza 730, więc jej szczęśliwość mamy w małej tablicy. Zliczamy do $K$-tej.

## Krok po kroku (przejście przez kod)

K-ta liczba z [L,U], która jest pierwsza i "jednokwadratowa" (szczęśliwa:
iteracja sumy kwadratów cyfr dochodzi do 1). Sito segmentowe + tablica
sum kwadratów cyfr dla 3-cyfrowych bloków. Dla dużych zakresów wolne
(czysty Python) – wersja C++ jest szybka.

**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O((U-L)\log\log U)$. Czysty Python jest wolny dla pełnego zakresu $10^9$ (zalecany C++).

## Przykład

Wejście:
```
12 33 5
```
Wyjście:
```
-1
```

## Uwagi

Czysty Python jest wolny dla pełnego zakresu 10^9; wersja C++ jest przeznaczona do dużych danych.

## Pliki

- [`zad4.py`](zad4.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad4.cpp`](zad4.cpp) — rozwiązanie w C++17
- [`zad4.ipynb`](zad4.ipynb) — notebook z objaśnieniem krok po kroku
