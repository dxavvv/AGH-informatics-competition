# Etap III, 2022/23 — treści zadań

Oryginał (PDF): [tresci.pdf](tresci.pdf). Poniżej treści w wersji tekstowej; rozwiązania w podkatalogach.

## Zadanie 1: Sudoku

W poprawnym sudoku $9\times9$ zamieniono miejscami dwa małe kwadraty $3\times3$ (numerowane wierszami 1–9). Wskazać numery zamienionych kwadratów rosnąco.

**Przykład:** z treści $\Rightarrow$ `5 9`.

## Zadanie 2: Przekątne

Ciąg: $A_1=A_2=1$, $A_n=(A_{n-2}\bmod10)+A_{n-1}$. Tablicę $N\times N$ ($N\le40$) wypełniamy kolejnymi wyrazami po spirali zgodnej z ruchem wskazówek zegara od lewego górnego rogu, począwszy od wyrazu $P\le10$. Wypisać sumę elementów leżących na obu przekątnych.

**Przykład:** $N=3$, $P=7\Rightarrow$ `159`.

## Zadanie 3: Przedziały

Przedziały domknięte $[a_i,b_i]$ generuje funkcja `gen(X,Y)` (generator liniowy modulo $2^{32}$, $X,Y\in[5,10^6]$). Znaleźć przedział zawierający najwięcej innych przedziałów i wypisać ich liczbę.

**Przykład:** `5 10` $\Rightarrow$ `3`.

## Zadanie 4: Rurociąg

Z $N\le40$ rur o długościach $L_i\in[1,50]$ zbudować rurociąg o długości $S$, używając minimalnej liczby rur (każdej co najwyżej raz). Brak: `BRAK`.

**Przykład:** `2 7 4 3 11`, $S=16\Rightarrow$ `3`.

## Zadanie 5: Przelot

Układ $N$ planet z listą $E$ bezpośrednich przelotów $(u,v,t)$ (nieskierowanych). Planety leżące przy osobliwościach są połączone zagięciem czasoprzestrzeni – przelot między nimi trwa 0. Znaleźć najkrótszy czas z $A$ do $B$ lub `BRAK`.

**Przykład:** z treści $\Rightarrow$ `13`.
