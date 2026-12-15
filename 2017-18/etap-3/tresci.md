# Etap III, 2017/18 — treści zadań

Oryginał (PDF): [tresci.pdf](tresci.pdf). Poniżej treści w wersji tekstowej; rozwiązania w podkatalogach.

## Zadanie 1: Liczby Armstronga – odwrócenie

Dla $N$-cyfrowej liczby suma $N$-tych potęg jej cyfr jest też liczbą $N$-cyfrową. Dla danego wyniku $n<10^{11}$ znaleźć największą liczbę, która go daje. Przykład: $216\to 600$ (354, 543 i 600 dają 216).

## Zadanie 2: Fibonacci – sumy fragmentów

Ciąg Fibonacciego: $f_0=f_1=1$. Dla $0<N<10^6$ wypisać najmniejszą liczbę większą od $N$, która nie jest sumą spójnego fragmentu ciągu. Przykład: $17\to 22$ (liczby 9, 14, 15, 17, 22 nie są sumami).

## Zadanie 3: Wspólna cyfra

Dany jest ciąg $N<10^6$ liczb $a_i<10^9$. Znaleźć długość najdłuższego spójnego fragmentu, którego wszystkie liczby mają wspólną cyfrę. Przykład: `12 24 9844 1490 2381 3 72`$\to 3$.

## Zadanie 4: Skoki po czynnikach pierwszych

Dana jest tablica $T$ ($N\le 10^6$, $1<T_i\le 10^5$). Z pozycji $i$ można skoczyć na $i+k$, gdzie $k$ jest czynnikiem pierwszym $T_i$ mniejszym od $T_i$. Znaleźć minimalną liczbę skoków z $0$ do $N-1$ lub $-1$. Przykład: $(10,8,25,6,12,21,6,4,5)\to 2$.

## Zadanie 5: Podział na liczby pierwsze

Dany jest napis binarny zaczynający się od 1 (długość $<255$). Policzyć sposoby jego podziału na kawałki będące zapisami binarnymi liczb pierwszych (długość kawałka $\le 32$, bez zer wiodących), tworzących ciąg ściśle rosnący. Przykład: `11111101`$\to 2$.

## Zadanie 6: Najmniejsza nieosiągalna suma

Dane $N\le 20$ liczb $S_i\le 10^5$. Znaleźć najmniejszą dodatnią liczbę całkowitą, której nie da się uzyskać jako sumy podzbioru. Przykład: $(5,1,2)\to 4$.
