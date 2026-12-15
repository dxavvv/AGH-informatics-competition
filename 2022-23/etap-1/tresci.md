# Etap I, 2022/23 — treści zadań

Oryginał (PDF): [tresci.pdf](tresci.pdf). Poniżej treści w wersji tekstowej; rozwiązania w podkatalogach.

## Zadanie 1: Fibonacci (zadanie testowe)

Sprawdzić, czy liczba naturalna $N\le10^{20}$ jest iloczynem dwóch różnych wyrazów ciągu Fibonacciego. Odpowiedź: `TAK` lub `NIE`. Przyjęto ciąg $1,1,2,3,5,\dots$ i różne *pozycje* (więc $1=1\cdot1$ daje `TAK`).

**Przykłady:** $39=3\cdot13\Rightarrow$ `TAK`; $38\Rightarrow$ `NIE`.

## Zadanie 2: Liczba wymierna

Dla liczb naturalnych $L,M\le10^6$ wypisać „ładne” rozwinięcie dziesiętne ułamka $L/M$: skończone (`0.5`), okresowe z okresem w nawiasie (`0.1(23)`) lub całkowite (`2`).

**Przykład:** `61 495` $\Rightarrow$ `0.1(23)`.

## Zadanie 3: Liczby złożone

Do zbudowania liczby w systemie dwójkowym używamy dokładnie $A$ zer i $B$ jedynek ($1\le A,B\le10$), a najstarszy bit to 1. Policzyć, ile takich liczb jest złożonych.

**Przykład:** `3 2` $\Rightarrow$ `3` (18, 20, 24).

## Zadanie 4: Labirynt

W labiryncie $N\times N$ ($3\le N\le20$) idziemy z $(0,0)$ do $(N-1,N-1)$, tylko w górę, w prawo i w dół, bez powrotu do odwiedzonych komnat. Maksymalizujemy liczbę odwiedzonych komnat (bez startowej). Gdy brak drogi: `BRAK`.

**Przykład:** labirynt $4\times4$ z treści $\Rightarrow$ `12`.

## Zadanie 5: Liczba pierwsza

Znaleźć najmniejszą liczbę pierwszą o sumie cyfr $N$ ($2\le N\le100$) i cyfrach w porządku niemalejącym. Gdy nie istnieje: `BRAK`.

**Przykład:** $N=13\Rightarrow$ `67`.

## Zadanie 6: Ciąg

Dany jest ciąg $N$ dodatnich ułamków $L_i/M_i$ ($3\le N\le1000$, $L_i,M_i\le1000$). Wyznaczyć długość najdłuższego spójnego fragmentu (co najmniej 3 elementy) będącego ciągiem geometrycznym, albo `BRAK`.

**Przykład:** `1/10, 1/8, 1/4, 1/2, 3/4, 9/8, 27/16, 1/2` $\Rightarrow$ `4`.
