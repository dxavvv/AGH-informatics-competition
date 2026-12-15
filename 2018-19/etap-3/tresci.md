# Etap III, 2018/19 — treści zadań

Oryginał (PDF): [tresci.pdf](tresci.pdf). Poniżej treści w wersji tekstowej; rozwiązania w podkatalogach.

## Zadanie 1: Ostatnia niezerowa cyfra silni

Dla $0\le n<10^{10}$ podać ostatnią niezerową cyfrę $n!$. Przykład: $10\to 8$.

## Zadanie 2: Super palindromy pierwsze

Liczba jest super palindromem pierwszym, jeśli jest palindromem pierwszym i po odrzuceniu skrajnych cyfr (wielokrotnie) zawsze pozostaje palindrom pierwszy. Policzyć takie liczby mniejsze od $n<10^{10}$. Przykład: $200\to 7$.

## Zadanie 3: Cyfry pierwiastka

Obliczyć sumę $n$ pierwszych cyfr po przecinku liczby $\sqrt m$, $m\le 10^8$, $n<100$. Przykład: $m=2,n=4\to 11$ (cyfry 4142).

## Zadanie 4: Kwadrat z największą liczbą punktów

Dane $N\le 10^5$ punktów (współrzędne do $10^6$ co do modułu, powtórzenia dozwolone) i bok $M\le 10^5$. Znaleźć maksymalną liczbę punktów w kwadracie $M\times M$ o bokach równoległych do osi (z brzegiem).

## Zadanie 5: Kolejne jedynki

Dla $n\le 2^{50}-1$ i $k\le 50$ znaleźć najmniejsze $m\ge n$, które w zapisie binarnym ma co najmniej $k$ kolejnych jedynek. Przykład: $5,2\to 6$.

## Zadanie 6: Dekompresja

Napis skompresowany zawiera fragmenty `[DX]`, gdzie $D$ to cyfra, a $X$ napis (może zawierać zagnieżdżone nawiasy), oznaczające $D$ powtórzeń $X$. Rozpakować napis. Przykład: `c[6ab]c`$\to$`cababababababc`.
