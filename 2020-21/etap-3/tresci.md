# Etap III, 2020/21 — treści zadań

Oryginał (PDF): [tresci.pdf](tresci.pdf). Poniżej treści w wersji tekstowej; rozwiązania w podkatalogach.

## Zadanie 1: Last Digit

Dla danej liczby $S\le 10^{18}$ znaleźć liczbę $X$ taką, że $X+\lfloor X/10\rfloor+\lfloor X/100\rfloor+\dots=S$. Jeśli takiej liczby nie ma, wypisać $-1$. Przykład: $1370\to 1234$.

## Zadanie 2: Odd Divisor

Niech $f(x)$ oznacza największy nieparzysty dzielnik $x$. Obliczyć $\sum_{x=1}^{N} f(x)$ dla $N\le 10^9$. Przykład: $7\to 21$.

## Zadanie 3: Największy substring

Dla napisu $s$ ($|s|\le 50$) wypisać leksykograficznie największy podciąg (powstały przez usunięcie dowolnych znaków). Przykład: `test`$\to$`tt`.

## Zadanie 4: Ring

Dany jest napis $s$ długości $n\ge 3$; nieskończenie okresowo $t=sss\dots$ Wybieramy przesunięcie $o\ge 0$ i liczbę pierwszą $p<n$ i budujemy napis $t[o],t[o+p],\dots,t[o+(n-1)p]$. Wypisać leksykograficznie najmniejszy możliwy. Przykład: `cba`$\to$`abc`.

## Zadanie 5: The OR Game

Dane są różne liczby $T_1,\dots,T_N$ ($N\le 20$) i liczba $G\le 10^9$. Jaka jest najmniejsza liczba elementów, które trzeba usunąć, by $G$ nie dało się uzyskać jako alternatywa (OR) niepustego podzbioru? Przykład: $G=7$, $T=\{1,2,4,7,8\}\to 2$.
