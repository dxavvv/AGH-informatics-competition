# Etap I, 2023/24 — treści zadań

Oryginał (PDF): [tresci.pdf](tresci.pdf). Poniżej treści w wersji tekstowej; rozwiązania w podkatalogach.

## Zadanie 1: Liczba e

Liczba $e=\sum_{k\ge0}1/k!$. Wyznaczyć $e$ z dokładnością $N$ miejsc po przecinku ($3\le N\le10000$) i wypisać sumę wszystkich cyfr.

**Przykład:** $N=4$: $2,7182$ $\Rightarrow$ `20` (cyfry są obcięte, nie zaokrąglone).

## Zadanie 2: Zgodny sąsiad

Liczby są zgodne, gdy dzielą się przez te same liczby pierwsze (mają ten sam zbiór dzielników pierwszych), np. $(6,24)$, $(40,50)$. Ciąg: $A_{n+1}=(3A_n)\bmod53$. Tablica $N\times N$ ($N\le1000$) jest wypełniona wierszami wyrazami ciągu, $A_1\in[1,100]$. Policzyć pola mające co najmniej jednego zgodnego sąsiada (4 kierunki).

**Przykład:** $N=4$, $A_1=9$ $\Rightarrow$ `4`.

## Zadanie 3: Słowo

Słowo z małych liter ($3\le N\le100$) tniemy na co najmniej dwa kawałki, z których każdy zawiera samogłoskę. Policzyć liczbę sposobów cięcia. Przyjęto samogłoski `a,e,i,o,u,y`.

**Przykład:** `ocena` $\Rightarrow$ `8`.

## Zadanie 4: Działki

Działki $1..N$ ($3\le N\le100$) mają ceny $C_i$. Sprzedane nie mogą być sąsiednie działki. Wyznaczyć maksymalny zysk.

**Przykład:** `12 8 4 13 5 9 2 8` $\Rightarrow$ `42`.

## Zadanie 5: Wyspy

Wyspy $0..N-1$ ($7\le N\le50$) połączone są lotami (koszt 8), promami (5) i mostami (1); macierz kosztów jest symetryczna, 0 oznacza brak połączenia. Znaleźć najtańszą trasę z $A$ do $B$, w której na każdej wyspie pośredniej zmienia się środek transportu, lub $-1$.

**Przykład:** z wyspy 5 do 2 $\Rightarrow$ `13` (prom 5, samolot 8).
