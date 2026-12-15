# Etap I, 2019/20 — treści zadań

Oryginał (PDF): [tresci.pdf](tresci.pdf). Poniżej treści w wersji tekstowej; rozwiązania w podkatalogach.

## Zadanie 1: Odcinki

Z odcinków o długości $AL$ budujemy $N$ odcinków o długości $DL$ (operacje: przecięcie, sklejenie), używając najmniej oryginałów, a przy tym najmniej cięć. Wypisać minimalną liczbę cięć.

**Przykłady:** `4 5 4` $\Rightarrow$ `3`; `5 500 1000` $\Rightarrow$ `3`.

## Zadanie 2: Ukryte liczby pierwsze

Tablica $R\times C$ ($\le7$) cyfr. Wybieramy po jednej cyfrze z każdego wiersza i sklejamy je w liczbę (zera wiodące dozwolone). Policzyć różne liczby pierwsze, które można tak otrzymać.

**Przykład:** z treści $\Rightarrow$ `11`.

## Zadanie 3: XOR

Tablica $x$ powstała jako $x[i]=a_0\oplus\dots\oplus a_{i-1}\oplus a_{i+1}\oplus\dots\oplus a_{N-1}$ dla liczb $a_i\in[0,2^{30})$; niektóre $x[i]$ to $-1$ (nieznane). Znaleźć najmniejszą możliwą sumę $a_i$ lub $-1$.

**Przykłady:** `1 -1 3` $\Rightarrow$ `3`; `0 0 1` $\Rightarrow$ `-1`.

## Zadanie 4: Król i pionki

Na szachownicy $N\times N$ ($N<500$) stoi $M<50$ białych pionków. Czarny król z $(0,0)$ ma dotrzeć do $(N-1,N-1)$, bijąc po drodze wszystkie pionki. Wyznaczyć minimalną liczbę ruchów króla.

**Przykład:** z treści $\Rightarrow$ `21`.

## Zadanie 5: Podział studentów

Podzielić $N\le300$ studentów na dwie równoliczne grupy o równych sumach punktów ($0\le W\le200$). Odpowiedź `TAK`/`NIE`.

**Przykład:** z treści $\Rightarrow$ `TAK`.

## Zadanie 6: Wieże

Na szachownicy $N\times N$ ($N<10^4$) stoi $M$ czarnych wież, które mogą bić się nawzajem. Wyznaczyć minimalną liczbę ruchów, po których zostanie jedna wieża.

**Przykład:** z treści $\Rightarrow$ `7`.
